#include "narrator.h"

#include <windows.h>

#include <algorithm>
#include <map>
#include <set>
#include <vector>

#include "../game/addresses.h"
#include "../game/lot.h"
#include "../game/neighborhood.h"
#include "../game/people.h"
#include "../game/rooms.h"
#include "../game/rtti.h"
#include "../game/simantics.h"
#include "../game/sounds.h"
#include "../game/ui.h"
#include "../game/view.h"
#include "../speech/speech.h"
#include "../util/log.h"
#include "../util/settings.h"
#include "../util/strings.h"
#include "../util/text.h"
#include "buffers.h"
#include "navigator.h"
#include "room_names.h"
#include "sim_watch.h"
#include "world.h"

namespace nav::narrator {
namespace {

using game::Balloon;
using game::BalloonKind;
using game::Ptr;
namespace grp = game::balloon;

constexpr ULONGLONG kSimRepeatMs = 15000;     // the same balloon over the same Sim: once per this
constexpr ULONGLONG kObjectRepeatMs = 60000;  // over an object (flies over the trash come and go)
// A tree that keeps showing balloons over the same Sim is spoken once and then stays quiet until
// it has been silent this long: a sleeping Sim's dreams (the bed's "Dream Topic", "Dream Person",
// "Dream Motive" trees cycle an icon every second or two), "Relationship Impact for Join" giving
// a "-" again and again, the idle thought about the same need. Route failures and shouts are
// always spoken.
constexpr ULONGLONG kTreeQuietMs = 30000;
constexpr ULONGLONG kVisitorPollMs = 100;
// A Sim is announced once it has stayed this long: the Unleashed raccoon ("El Bandito") is
// created and removes itself within half a second when nothing tempts it.
constexpr ULONGLONG kVisitorStayMs = 1000;
// The burglar comes in by the pedestrian portal and, when the house does not tempt him (seen at
// 5:48 on an almost empty lot), removes himself 2.5 s later: no alarm for that.
constexpr ULONGLONG kBurglarStayMs = 5000;
constexpr ULONGLONG kLotSettleMs = 8000;
constexpr ULONGLONG kVisitorNameWaitMs = 10000;  // a visitor with no name yet is announced once named
constexpr ULONGLONG kBillsPollMs = 1000;
constexpr ULONGLONG kProblemQuietMs = 30000;
constexpr ULONGLONG kBillsQuietMs = 3000;
constexpr ULONGLONG kSameLineMs = 5000;  // identical words from different objects

struct Shown {
    game::ShownBalloon record;  // what the game drew when the balloon was reported
    std::string text;           // "piensa: hambre"
};

struct Visitor {
    Ptr person = 0;
    std::string name;
    std::string burglarShout;  // the game's cry when it is the burglar, else empty
    bool waitsForGreeting = false;  // the pizza man: he leaves with the pizza unless greeted
    bool ghost = false;        // a grave brought it out
    std::string reaperFor;     // the Grim Reaper: the dying Sim who brought him
    ULONGLONG since = 0;       // first seen
    bool announced = false;    // its arrival was said (or it was already there)
};

struct State {
    uintptr_t lot = 0;                            // the lot the state belongs to (game::LotIdentity)
    std::map<int, Shown> shown;                   // by owner id
    std::map<std::string, ULONGLONG> spokenAt;    // "<owner id>|<line>" -> when
    std::map<std::pair<int, int>, ULONGLONG> treeSeen;  // (owner id, tree) -> its last balloon
    struct RelationSign {
        std::string line;
        int neighborId;
        ULONGLONG at;
    };
    std::vector<RelationSign> relationSigns;       // + / - balloons waiting (FlushRelationSigns)
    std::map<int, ULONGLONG> alertSaid;           // by game::SoundAlert: when it was last spoken
    std::map<int, Visitor> visitors;              // by object id: Sims from outside the family
    bool visitorsSeeded = false;
    ULONGLONG lotSince = 0;                       // when this lot was first seen
    ULONGLONG visitorsPolled = 0;
    std::set<int> bills;                          // ids of the unpaid bills by the mailbox
    bool billsSeeded = false;
    ULONGLONG billsPolled = 0;
    ULONGLONG billsArrivedAt = 0;                 // the last new bill, while its line waits
    std::map<int, bool> potionReady;              // by chemistry set id: its potion was ready
    std::map<int, std::string> problems;          // by object id: what is broken, leaking or burning
    std::map<std::string, ULONGLONG> problemSaid;  // by its words: when one was last added
    bool problemsSeeded = false;
};

std::map<int, ULONGLONG> g_relationSignAt;  // by neighbor ID: the last + / - balloon over the Sim
State g;
// A trip: a travel map (Old Town, Studio Town, downtown, vacation, Magic Town) leads to it; the
// plain neighborhood, or going from lot to lot (the ride home), ends it. Not reset with the lot.
bool g_onTrip = false;
// The lot chosen on a travel map, said on arrival (the lot view stays the same window, so the
// screen itself says nothing new); forgotten after a while (a cancelled choice).
std::string g_destination;
// Some objects of the lot being watched (object, id): the identity is a furniture fingerprint,
// which moving or selling furniture also changes; a lot really changed only when these are gone.
std::vector<std::pair<Ptr, int>> g_lotSample;
// The last lot seen, and whether a map (the neighborhood or a travel map) came since: kept
// through resets, so a lot that follows another with no map between is the ride home.
uintptr_t g_previousLot = 0;
bool g_mapSince = true;

std::vector<std::pair<Ptr, int>> SampleLot() {
    std::vector<std::pair<Ptr, int>> out;
    for (const game::LotObject& o : game::LotObjects()) {
        if (o.person) continue;
        out.push_back({o.object, o.id});
        if (out.size() == 20) break;
    }
    return out;
}

uintptr_t g_visit = 0;  // LotVisit

bool SampleStillHere() {
    if (g_lotSample.empty()) return false;
    size_t same = 0;
    for (const auto& [object, id] : g_lotSample) {
        game::LotObject o;
        same += game::GetObject(object, &o) && o.id == id;
    }
    return same * 2 > g_lotSample.size();
}
ULONGLONG g_destinationAt = 0;
constexpr ULONGLONG kDestinationMs = 180000;

// Verbosity levels as saved in SimsAccess.ini ("narrator").
enum Verbosity { kOff = 0, kWarnings = 1, kEverything = 2 };
int g_verbosity = -1;  // read from the settings on first use

int CurrentVerbosity() {
    if (g_verbosity < 0) {
        g_verbosity = util::GetSetting("narrator", kEverything);
        if (g_verbosity < kOff || g_verbosity > kEverything) g_verbosity = kEverything;
    }
    return g_verbosity;
}

bool Contains(const std::vector<int>& ids, int id) { return std::find(ids.begin(), ids.end(), id) != ids.end(); }

// Whose conversations are spoken (Ctrl+Shift+N, "social" in SimsAccess.ini): talk balloons,
// socials' icons, the + / - after them and relationship numbers. Testers wanted to hear what
// visitors answer their Sims and how other Sims get on.
int g_social = -1;  // read from the settings on first use

int CurrentSocial() {
    if (g_social < 0) {
        g_social = util::GetSetting("social", kSocialWithFamily);
        if (g_social < kSocialNobody || g_social > kSocialEveryone) g_social = kSocialWithFamily;
    }
    return g_social;
}

// ---- What a balloon shows, in words --------------------------------------------------------

// Conversation topics: three icons per interest, in the order of the game's interests (Live.iff
// STR# 140; the sprites are labelled the same way), then the careers.
const Str kInterests[] = {Str::InterestTravel, Str::InterestMoney,    Str::InterestPolitics, Str::InterestSixties,
                          Str::InterestWeather, Str::InterestSports,  Str::InterestMusic,    Str::InterestOutdoors,
                          Str::InterestToys,    Str::InterestAliens,  Str::InterestPets,     Str::InterestSchool,
                          Str::InterestExercise, Str::InterestFood,   Str::InterestParties,  Str::InterestStyle,
                          Str::InterestHollywood, Str::InterestTechnology, Str::InterestRomance};
const Str kCareers[] = {Str::CareerBusiness, Str::CareerEntertainment, Str::CareerLaw,         Str::CareerCrime,
                        Str::CareerMedicine, Str::CareerMilitary,      Str::CareerPolitics,    Str::CareerAthletics,
                        Str::CareerScience,  Str::CareerXtreme,        Str::CareerMusic,       Str::CareerSlacker,
                        Str::CareerParanormal, Str::CareerJournalism,  Str::CareerHacker,      Str::CareerUnemployed};
const Str kHeadlines[] = {Str::HeadlineHate, Str::HeadlineStress, Str::HeadlineSurprise,
                          Str::HeadlineIdea, Str::HeadlineLove,   Str::HeadlineDrunk,
                          Str::HeadlineHurt, Str::HeadlineSmell,  Str::HeadlineFlies};
const Str kRouteFailures[] = {Str::RouteNoChair, Str::RouteNoDoor, Str::RouteWall, Str::RouteNotLevel,
                              Str::RouteNoLadder};

// The social group (Behavior.iff STR# 506, "Relationship/Social/Debug"). Its routing icons
// (moving out of the way, waiting, ...) are debugging aids of the route_balloons cheat.
bool SocialIcon(int index, Str* out) {
    static const Str kInteractions[] = {Str::SocialHug,  Str::SocialGift,  Str::SocialBackRub, Str::SocialCheerUp,
                                        Str::SocialEntertain, Str::SocialTickle, Str::SocialBrag, Str::SocialSlap,
                                        Str::SocialScare, Str::SocialTease, Str::SocialAttack};
    if (index >= 1 && index <= 11) {
        *out = kInteractions[index - 1];
        return true;
    }
    switch (index) {
    case 12: *out = Str::BalloonNeedsChair; return true;
    case 13: *out = Str::BalloonInUse; return true;
    case 14: *out = Str::BalloonCantGetThere; return true;
    case 15: *out = Str::BalloonRelationUpMuch; return true;
    case 16: *out = Str::BalloonRelationUp; return true;
    case 17: *out = Str::BalloonRelationDown; return true;
    case 18: *out = Str::BalloonRelationDownMuch; return true;
    case 19: *out = Str::BalloonPizza; return true;
    case 29: *out = Str::RouteWall; return true;
    case 30: *out = Str::BalloonFriends; return true;
    case 31: *out = Str::BalloonRomance; return true;
    case 33: *out = Str::BalloonCrush; return true;
    case 34: *out = Str::BalloonFameUpMuch; return true;
    case 35: *out = Str::BalloonFameUp; return true;
    case 36: *out = Str::BalloonFameDown; return true;
    case 37: *out = Str::BalloonFameDownMuch; return true;
    }
    return false;
}

bool MotiveIcon(int index, Str* out) {
    switch (index) {  // the motive icons that exist (Sprites.iff 200-213)
    case 0: *out = Str::RatingHunger; return true;
    case 1: *out = Str::RatingBladder; return true;
    case 3: *out = Str::RatingHygiene; return true;
    case 4: *out = Str::RatingEnergy; return true;
    case 5: *out = Str::RatingComfort; return true;
    case 6: *out = Str::RatingFun; return true;
    case 10: *out = Str::NeedSocial; return true;
    case 13: *out = Str::RatingRoom; return true;
    }
    return false;
}

std::string ObjectNameById(int id) {
    game::LotObject o;
    if (!game::GetObject(game::ObjectById(id), &o)) return "";
    return o.person ? game::ObjectName(o) : world::DisplayName(o);
}

// The icon's meaning ("hambre", "Deportes", "Silla de comedor"); empty for icons without one.
std::string Content(const Balloon& b) {
    Str s;
    switch (b.group) {
    case grp::kConversation:
        if (b.index >= 0 && b.index < 57) return S(kInterests[b.index / 3]);
        if (b.index >= 57 && b.index < 73) return util::Format(S(Str::TopicWork), S(kCareers[b.index - 57]));
        if (b.index == 73) return S(Str::TopicBored);
        if (b.index == 74 || b.index == 75) return S(Str::TopicBadMood);
        return "";
    case grp::kConversation2: return b.index >= 0 && b.index < 3 ? S(Str::TopicMagic) : "";
    case grp::kMotive: return MotiveIcon(b.index, &s) ? S(s) : "";
    case grp::kRelationship:
        if (b.index == 0) return S(Str::BalloonRomance);
        if (b.index == 1) return S(Str::BalloonFriends);
        return "";
    case grp::kHeadline: return b.index >= 0 && b.index < 9 ? S(kHeadlines[b.index]) : "";
    case grp::kSocial: return SocialIcon(b.index, &s) ? S(s) : "";
    case grp::kPicture:
        if (b.pictureNeighborId >= 0) return game::NeighborName(b.pictureNeighborId);
        return ObjectNameById(b.pictureObjectId);
    case grp::kRouteFailure: return b.index >= 0 && b.index < 5 ? S(kRouteFailures[b.index]) : "";
    case grp::kProgress: {
        static const Str kKinds[] = {Str::ProgressSkill, Str::ProgressRepair, Str::ProgressInterest};
        if (b.index < 0 || b.index >= 30) return "";
        return util::Format(S(kKinds[b.index / 10]), b.index % 10 * 10);
    }
    }
    return "";
}

bool RouteTrouble(const Balloon& b) { return b.routeFailure || b.group == grp::kRouteFailure; }

// "Bella piensa: hambre" (named) or "piensa: hambre" (for the object browser).
std::string Line(const Balloon& b, const std::string& content, const std::string& name) {
    bool named = !name.empty();
    const char* n = name.c_str();
    const char* c = content.c_str();
    if (RouteTrouble(b)) {
        if (b.group == grp::kPicture)
            return named ? util::Format(S(Str::BalloonRouteBlocked), n, c) : util::Format(S(Str::ShownRouteBlocked), c);
        return named ? util::Format(S(Str::BalloonRouteFailed), n, c) : util::Format(S(Str::ShownRouteFailed), c);
    }
    switch (b.kind) {
    case BalloonKind::Thought:
        return named ? util::Format(S(Str::BalloonThinks), n, c) : util::Format(S(Str::ShownThinks), c);
    case BalloonKind::Scream:
        return named ? util::Format(S(Str::BalloonShouts), n, c) : util::Format(S(Str::ShownShouts), c);
    case BalloonKind::Speak:
        return named ? util::Format(S(Str::BalloonSays), n, c) : util::Format(S(Str::ShownSays), c);
    case BalloonKind::None: break;
    }
    return named ? util::Format(S(Str::BalloonShows), n, c) : content;
}

// A balloon of a conversation: what is said, the socials' icons, the + / - after them.
bool Conversational(const Balloon& b) {
    return b.kind == BalloonKind::Speak || b.group == grp::kConversation || b.group == grp::kConversation2 ||
           b.group == grp::kSocial || b.group == grp::kRelationship;
}

// Whose balloons are spoken: everything over objects; the family's thoughts and shouts, a
// visitor's shouts (and every thought with the scope "everyone"); conversations by the scope
// (Ctrl+Shift+N). Skill progress bars are not spoken (every tenth of a skill point; the game
// announces each point gained itself) but stay in the object browser's description. The others
// are logged.
bool Speak(const Balloon& b, bool person, bool family, bool withFamily) {
    if (b.group == grp::kProgress) return false;
    if (!person || RouteTrouble(b)) return true;
    int scope = CurrentSocial();
    if (!Conversational(b)) return family || b.kind == BalloonKind::Scream || scope == kSocialEveryone;
    switch (scope) {
    case kSocialEveryone: return true;
    case kSocialWithFamily: return family || withFamily;
    case kSocialFamily: return family;
    }
    return false;
}

// Whether a Sim from outside the family is busy with one of the family: the balloon's stack
// object, either one's running action with the other (actions name the other Sim).
bool TalkingWithFamily(const Balloon& b, Ptr owner, const std::vector<int>& family) {
    game::LotObject other;
    if (b.otherId != b.ownerId && game::GetObject(game::ObjectById(b.otherId), &other) && other.person &&
        Contains(family, game::SimNeighborId(other.object)))
        return true;
    int ownerId = game::SimNeighborId(owner);
    std::string ownerName = game::NeighborName(ownerId);
    for (const game::SimAction& a : game::SimActionList(ownerId))
        if (a.running && !a.target.empty())
            for (int id : family)
                if (a.target == game::NeighborName(id)) return true;
    if (ownerName.empty()) return false;
    for (int id : family)
        for (const game::SimAction& a : game::SimActionList(id))
            if (a.running && a.target == ownerName) return true;
    return false;
}

std::string Trimmed(const std::string& s) {
    size_t first = s.find_first_not_of(' ');
    if (first == std::string::npos) return "";
    return s.substr(first, s.find_last_not_of(' ') - first + 1);
}

void Report(const Balloon& b, const std::vector<int>& family) {
    Ptr owner = game::ObjectById(b.ownerId);
    game::LotObject o;
    if (!game::GetObject(owner, &o)) return;
    std::string content = Trimmed(Content(b));  // some catalog names start with a space
    if (content.empty()) {
        Log("balloon over #%d: group %d icon %d kind %d (tree 0x%x) has no words", b.ownerId, b.group, b.index,
            (int)b.kind, b.tree);
        return;
    }
    // A topic crossed out in conversation: the speaker is not interested in it (verified on two
    // Sims: crossed topics had interest 6 or less, plain ones 7 or more).
    if (b.crossed)
        content = util::Format(S(b.kind == BalloonKind::Speak ? Str::BalloonNotInterested : Str::BalloonCrossedOut),
                               content.c_str());
    Shown shown;
    game::BalloonShownOver(owner, &shown.record);
    shown.text = Line(b, content, "");
    g.shown[b.ownerId] = shown;

    std::string name = Trimmed(o.person ? game::ObjectName(o) : world::DisplayName(o));
    if (name == content) name.clear();  // the flies' own balloon: "moscas", not "moscas: moscas"
    std::string line = Line(b, content, name);
    bool inFamily = o.person && Contains(family, game::SimNeighborId(owner));
    bool withFamily = o.person && !inFamily && TalkingWithFamily(b, owner, family);
    bool speak = Speak(b, o.person, inFamily, withFamily);
    // The + or - after a social: when it concerns the selected Sim the family watch says it with
    // the number (polled once a second), so the balloon waits a moment and is dropped then.
    bool relationSign = b.group == grp::kSocial && b.index >= 15 && b.index <= 18 && o.person;
    if (relationSign) g_relationSignAt[game::SimNeighborId(owner)] = GetTickCount64();
    ULONGLONG now = GetTickCount64();
    const char* quiet = speak ? "" : ", not spoken";
    if (speak && o.person && !RouteTrouble(b) && b.kind != BalloonKind::Scream) {
        auto seen = g.treeSeen.find({b.ownerId, b.tree});
        if (seen != g.treeSeen.end() && now - seen->second < kTreeQuietMs) {
            speak = false;
            quiet = ", repeating";
        }
    }
    g.treeSeen[{b.ownerId, b.tree}] = now;
    std::string key = std::to_string(b.ownerId) + "|" + line;
    auto last = g.spokenAt.find(key);
    if (speak && last != g.spokenAt.end() && now - last->second < (o.person ? kSimRepeatMs : kObjectRepeatMs)) {
        speak = false;
        quiet = ", said just now";
    }
    Log("balloon (tree 0x%x, group %d icon %d, over #%d, stack object #%d%s): %s", b.tree, b.group, b.index,
        b.ownerId, b.otherId, quiet, line.c_str());
    // The same words from another object (two food piles, both with flies) within a moment.
    auto sameWords = g.spokenAt.find("*|" + line);
    if (speak && sameWords != g.spokenAt.end() && now - sameWords->second < kSameLineMs) {
        speak = false;
        Log("balloon line said just now by another object: %s", line.c_str());
    }
    if (!speak) return;
    g.spokenAt[key] = now;
    g.spokenAt["*|" + line] = now;
    if (relationSign) {
        g.relationSigns.push_back({line, game::SimNeighborId(owner), now});
        return;
    }
    Announce(line, RouteTrouble(b) || b.kind == BalloonKind::Scream);
}

// Relationship signs held back: spoken unless the number for the same Sim came meanwhile.
constexpr ULONGLONG kRelationSignWaitMs = 1500;

void FlushRelationSigns() {
    ULONGLONG now = GetTickCount64();
    int selected = game::SelectedNeighborId();
    for (auto it = g.relationSigns.begin(); it != g.relationSigns.end();) {
        if (now - it->at < kRelationSignWaitMs) {
            ++it;
            continue;
        }
        bool covered = it->neighborId >= 0 &&
                       (it->neighborId == selected || simwatch::RelationSaidSince(it->neighborId, it->at - 500));
        if (covered) Record(it->line);
        else Announce(it->line, false);
        it = g.relationSigns.erase(it);
    }
}

// ---- Visitors ------------------------------------------------------------------------------

void PollVisitors(const std::vector<int>& family) {
    ULONGLONG now = GetTickCount64();
    if (now - g.visitorsPolled < kVisitorPollMs) return;
    g.visitorsPolled = now;
    if (family.empty()) return;  // the lot is still loading (or no family lives here)
    std::map<int, Visitor> present;
    for (Ptr person : game::LotPeople()) {
        if (Contains(family, game::SimNeighborId(person))) continue;
        game::LotObject o;
        if (!game::GetObject(person, &o)) continue;
        auto known = g.visitors.find(o.id);
        if (known != g.visitors.end()) {
            present[o.id] = known->second;
            continue;
        }
        Visitor v;  // new here; those present when the lot was first seen count as announced
        v.person = person;
        v.name = Trimmed(game::ObjectName(o));
        v.ghost = game::IsGhost(person);
        v.reaperFor = Trimmed(game::ReaperFor(person));
        v.burglarShout = Trimmed(game::BurglarShout(person));  // the game's own "¡Ladrón!"
        v.waitsForGreeting = game::ObjectInternalName(o).rfind("NPC Pizza Dude", 0) == 0;
        v.since = now;
        // Those present when the lot was first seen, or placed while it loads (a downtown lot
        // brings its crowd in over its first seconds), count as already there.
        v.announced = !g.visitorsSeeded || now - g.lotSince < kLotSettleMs;
        present[o.id] = v;
    }
    for (auto& [id, v] : present) {
        if (v.announced || now - v.since < (v.burglarShout.empty() ? kVisitorStayMs : kBurglarStayMs)) continue;
        // The name now: a service Sim is made from a template and named a moment after it is
        // placed ("*TemplatePerson" when a maid came, a tester).
        game::LotObject now_;
        if (game::GetObject(v.person, &now_)) {
            std::string name = Trimmed(game::ObjectName(now_));
            if (!name.empty()) v.name = name;
        }
        if (v.name.empty() && now - v.since < kVisitorNameWaitMs) continue;  // not named yet
        v.announced = true;
        if (v.name.empty()) continue;
        if (v.ghost) {
            Announce(util::Format(S(Str::GhostAppeared), v.name.c_str()), false);
            continue;
        }
        if (!v.reaperFor.empty()) {  // a Sim of the lot is dying
            Announce(util::Format(S(Str::ReaperCame), v.name.c_str(), v.reaperFor.c_str()), true);
            continue;
        }
        std::string line = util::Format(S(Str::VisitorArrived), v.name.c_str());
        // At ultra speed he is gone in seconds: what to do comes with the arrival.
        if (v.waitsForGreeting) Announce(line + ". " + S(Str::PizzaGreetHint), true);
        else if (v.burglarShout.empty()) Announce(line, false);
        else Announce(v.burglarShout + " " + line, true);
    }
    for (const auto& [id, v] : g.visitors)
        if (!present.count(id) && v.announced && !v.name.empty())
            Announce(util::Format(S(v.ghost ? Str::GhostLeft : Str::VisitorLeft), v.name.c_str()), false);
    g.visitors = std::move(present);
    g.visitorsSeeded = true;
}

// What breaks, leaks or burns, as it happens: the game has no dialog for it, a sighted player sees
// the sparks, the water and the flames. Several alike (a fire spreading, a puddle growing) are one
// line until none has been added for a while.
void PollProblems(ULONGLONG now) {
    std::map<int, std::string> problems;
    for (const game::LotObject& o : game::LotObjects()) {
        std::string what = world::UrgentProblem(o);
        if (!what.empty()) problems[o.id] = what;
    }
    std::vector<rooms::NamedRoom> named;
    for (const auto& [id, what] : problems) {
        if (g.problems.count(id)) continue;
        ULONGLONG& said = g.problemSaid[what];
        bool fresh = !said || now - said > kProblemQuietMs;
        said = now;
        if (!g.problemsSeeded || !fresh || now - g.lotSince < kLotSettleMs) continue;
        game::LotObject o;
        std::string line = what;
        if (game::GetObject(game::ObjectById(id), &o)) {
            if (named.empty()) named = rooms::NameRooms(game::LotObjects());
            std::string room = rooms::NameOf(named, game::RoomAt(o.level, o.x >> 4, o.y >> 4));
            if (!room.empty()) line += ", " + room;
        }
        Announce(line, true);
    }
    g.problems = std::move(problems);
    g.problemsSeeded = true;
}

// The bills come to the mailbox as objects ("Bills"); a sighted player sees the envelopes, and
// the repo man comes for furniture when they stay unpaid.
void PollBills() {
    ULONGLONG now = GetTickCount64();
    if (now - g.billsPolled < kBillsPollMs) return;
    g.billsPolled = now;
    std::set<int> bills;
    std::map<int, bool> potions;
    for (const game::LotObject& o : game::LotObjects()) {
        if (game::ObjectInternalName(o) == "Bills") bills.insert(o.id);
        // A chemistry set's potion that becomes ready is said with its color (a sighted player
        // sees the flask); the browser's line keeps saying it.
        int type = -1, progress = 0;
        if (o.person || !game::ChemistryPotion(o.object, &type, &progress)) continue;
        bool ready = type >= 0 && progress >= game::addr::objattr::kPotionReady;
        auto was = g.potionReady.find(o.id);
        if (ready && was != g.potionReady.end() && !was->second)
            Announce(util::Format(S(Str::BalloonShows), world::DisplayName(o).c_str(),
                                  world::PotionState(o.object).c_str()), false);
        potions[o.id] = ready;
    }
    g.potionReady = std::move(potions);
    PollProblems(now);
    bool arrived = false;
    for (int id : bills) arrived |= !g.bills.count(id);
    // They come one by one within seconds: one line once no new one has come for a moment.
    if (arrived && g.billsSeeded && now - g.lotSince >= kLotSettleMs) g.billsArrivedAt = now;
    if (g.billsArrivedAt && !arrived && now - g.billsArrivedAt >= kBillsQuietMs) {
        g.billsArrivedAt = 0;
        if (!bills.empty()) Announce(util::Format(S(Str::BillsArrived), (int)bills.size()), false);
    }
    g.bills = std::move(bills);
    g.billsSeeded = true;
}

void ReportTaken(const game::TakenObject& t) {
    std::string value = util::Money(t.value);
    std::string taker = Trimmed(t.taker), object = Trimmed(t.object);
    std::string line;
    if (!taker.empty())
        line = t.value > 0 ? util::Format(S(Str::ObjectTakenBy), taker.c_str(), object.c_str(), value.c_str())
                           : util::Format(S(Str::ObjectTakenByNoValue), taker.c_str(), object.c_str());
    else
        line = t.value > 0 ? util::Format(S(Str::ObjectGone), object.c_str(), value.c_str())
                           : util::Format(S(Str::ObjectGoneNoValue), object.c_str());
    Announce(line, true);
}

// ---- Sounds whose meaning the sound does not give ---------------------------------------------

// A car honks again and again while it waits: once per this long.
constexpr ULONGLONG kAlertRepeatMs = 20000;

Str AlertText(game::SoundAlert a) {
    using game::SoundAlert;
    switch (a) {
    case SoundAlert::Carpool: return Str::SoundCarpool;
    case SoundAlert::SchoolBus: return Str::SoundSchoolBus;
    case SoundAlert::PoliceCar: return Str::SoundPoliceCar;
    }
    return Str::SoundCarpool;
}

void ReportSound(const game::SoundEvent& e) {
    ULONGLONG now = GetTickCount64();
    auto last = g.alertSaid.find((int)e.alert);
    if (last != g.alertSaid.end() && now - last->second < kAlertRepeatMs) return;
    // Which car it is: the object playing the sound. A taxi says so; a carpool or school bus
    // only comes home, and on a trip (some of the family stayed home) a honk is traffic.
    game::LotObject car;
    std::string internal = game::GetObject(game::ObjectById(e.source), &car) ? game::ObjectInternalName(car) : "";
    bool taxi = internal.find("Taxi") != std::string::npos;
    bool van = internal.find("Vacation") != std::string::npos;  // "Car - Vacation Wagon" / "Van"
    if (van) {
        g.alertSaid[(int)e.alert] = now;
        Announce(S(Str::SoundVacationVan), true);
        return;
    }
    if (!taxi && g_onTrip) {
        Log("sound '%s' from #%d (%s): on a trip, traffic, not said", e.name.c_str(), e.source, internal.c_str());
        return;
    }
    g.alertSaid[(int)e.alert] = now;
    std::string line = S(taxi ? Str::SoundTaxi : AlertText(e.alert));
    Log("sound '%s' from #%d: %s", e.name.c_str(), e.source, line.c_str());
    Announce(line, true);
}

}  // namespace

void Reset() {
    g = State{};
    game::TakeBalloons();
    game::TakeTakenObjects();
    game::TakeSoundEvents();
    simwatch::Reset();
}

void Announce(const std::string& line, bool important) {
    int v = CurrentVerbosity();
    if (v == kEverything || (important && v == kWarnings)) buffers::Event(line);
    else Record(line);
}

bool RelationSignSince(int neighborId, unsigned long long since) {
    auto it = g_relationSignAt.find(neighborId);
    return it != g_relationSignAt.end() && it->second >= since;
}

void Record(const std::string& line) {
    Log("narrator (not spoken): %s", line.c_str());
    buffers::Record(line);
}

void CycleVerbosity() {
    int v = CurrentVerbosity();
    g_verbosity = v == kEverything ? kWarnings : v == kWarnings ? kOff : kEverything;
    util::SetSetting("narrator", g_verbosity);
    speech::Say(S(g_verbosity == kEverything ? Str::NarratorEverything
                  : g_verbosity == kWarnings ? Str::NarratorWarnings
                                             : Str::NarratorOff));
}

void CycleSocial() {
    int v = CurrentSocial();
    g_social = v == kSocialWithFamily ? kSocialEveryone
             : v == kSocialEveryone   ? kSocialFamily
             : v == kSocialFamily     ? kSocialNobody
                                      : kSocialWithFamily;
    util::SetSetting("social", g_social);
    speech::Say(S(g_social == kSocialEveryone ? Str::SocialEveryone
                  : g_social == kSocialWithFamily ? Str::SocialWithFamily
                  : g_social == kSocialFamily ? Str::SocialFamilyOnly
                                              : Str::SocialNobody));
}

int SocialScope() { return CurrentSocial(); }

void SayStatus() {
    if (!LotVisit()) {  // (a dialog over the lot is no reason not to answer)
        speech::Say(S(Str::NotOnLot));
        return;
    }
    speech::Say(simwatch::Status());
}

// The lot module is one object for every lot: a trip shows a map (the neighborhood, Old Town,
// downtown...) between two lots, and that is what tells the lots apart.
bool OnMap() {
    Ptr root = game::InputRoot();
    for (const char* map : {"cWinDowntown", "cWinVacation", "cWinStudiotown", "cWinMagicland"})
        if (game::IsKindOf(root, map)) {
            g_onTrip = true;
            return true;
        }
    if (game::IsKindOf(root, "cWinNeighborhood")) {
        g_onTrip = game::TravelMap(root) != 0;
        return true;
    }
    return false;
}

void NoteDestination(const std::string& name) {
    g_destination = name;
    g_destinationAt = GetTickCount64();
}

void Tick() {
    bool onMap = OnMap();
    if (onMap) g_mapSince = true;
    uintptr_t lot = onMap ? 0 : game::LotIdentity();
    // Just after a travel map the lot left behind still reads for a moment: still travelling.
    if (lot && g_mapSince && lot == g_previousLot && !g_destination.empty()) lot = 0;
    if (lot && g.lot && lot != g.lot && SampleStillHere()) {  // furniture moved or sold, same lot
        LogVerbose("narrator: lot identity %p -> %p, same objects: same lot", (void*)g.lot, (void*)lot);
        g.lot = lot;
    }
    if (lot != g.lot) {  // another lot, or none: nothing seen before applies
        g_visit++;
        if (lot && g.lot) g_onTrip = false;  // lot to lot: the ride home
        Reset();
        g.lot = lot;
        g.lotSince = GetTickCount64();
        if (lot && !g_destination.empty() && g.lotSince - g_destinationAt < kDestinationMs)
            Announce(util::Format(S(Str::ArrivedAt), g_destination.c_str()), true);
        else if (lot && !g_mapSince && g_previousLot && g_previousLot != lot)  // no map between: the ride home
            Announce(S(Str::ArrivedHome), true);
        if (lot) {
            g_previousLot = lot;
            g_mapSince = false;
        }
        if (lot) g_destination.clear();
        g_lotSample = lot ? SampleLot() : std::vector<std::pair<Ptr, int>>{};
        LogVerbose("narrator: lot %p", (void*)lot);
    }
    std::vector<Balloon> balloons = game::TakeBalloons();
    std::vector<game::TakenObject> taken = game::TakeTakenObjects();
    std::vector<game::SoundEvent> sounds = game::TakeSoundEvents();
    if (!lot) return;
    if (g.spokenAt.size() + g.treeSeen.size() > 500) {  // forget what is long past its quiet time
        ULONGLONG now = GetTickCount64();
        for (auto it = g.spokenAt.begin(); it != g.spokenAt.end();)
            it = now - it->second > kObjectRepeatMs ? g.spokenAt.erase(it) : std::next(it);
        for (auto it = g.treeSeen.begin(); it != g.treeSeen.end();)
            it = now - it->second > kTreeQuietMs ? g.treeSeen.erase(it) : std::next(it);
    }
    std::vector<int> family = game::FamilyNeighborIds();
    for (const Balloon& b : balloons) Report(b, family);
    for (const game::TakenObject& t : taken) ReportTaken(t);
    for (const game::SoundEvent& e : sounds) ReportSound(e);
    PollVisitors(family);
    PollBills();
    simwatch::Tick();
    FlushRelationSigns();
}

uintptr_t LotVisit() { return g.lot ? g_visit : 0; }

std::string ShownBalloon(Ptr object) {
    game::ShownBalloon now;
    if (!game::BalloonShownOver(object, &now)) return "";
    game::LotObject o;
    if (!game::GetObject(object, &o)) return "";
    auto it = g.shown.find(o.id);
    return it != g.shown.end() && it->second.record == now ? it->second.text : "";
}

}  // namespace nav::narrator
