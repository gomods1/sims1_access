// Sims and families: names and biographies by neighbor ID, the family picker's rows, need meters.
#pragma once

#include <string>
#include <vector>

#include "memory.h"

namespace game {

// Every Sim in the neighborhood has a neighbor ID. UTF-8; empty when unknown.
std::string NeighborName(int id);
std::string NeighborBio(int id);

// Family picker (cWinPickFamily): one cPickFamilyItem row per family.
std::string FamilyRowName(Ptr row);
std::vector<int> FamilyRowMemberIds(Ptr row);  // neighbor IDs of the visible portraits
std::vector<Ptr> FamilyRowMembers(Ptr row);    // the visible portraits (cPickFamilyItemMember)
int FamilyMemberId(Ptr portrait);              // neighbor ID, -1 if none

// A Sim's queued actions by name, the current one first ("Tomar un tentempié"). Empty when the
// Sim has none or the game's queue storage is not set up yet (before the first lot view).
std::vector<std::string> SimActions(int neighborId);

// The same queue with each entry's state: running = the interaction the Sim is doing now (the
// others wait their turn).
struct SimAction {
    std::string name;
    bool running = false;
    bool byPlayer = false;  // queued by the player (not the Sim's free will)
    int priority = 0;       // the queue record's: 50 the player's, 2 free will, more for what pushes in
    std::string target;     // the other Sim it is done with ("Saludar" Elvira), else empty
    std::string Spoken() const;  // "Saludar, con Elvira"
};
std::vector<SimAction> SimActionList(int neighborId);
bool ActionIconCancelled(Ptr icon);  // the queue's icon is crossed out: cancelled, winding down
constexpr int kPlayerActionPriority = 50;  // what the player chose from a menu

// A Sim's job hours as the game's job popup gives them: false when unemployed.
bool JobHours(int neighborId, int* startHour, int* endHour);
std::string HourText(int hour);  // in the game's own format

// A Sim's needs, -100 (empty) .. 100 (full), by motive number (Behavior.iff STR# 134).
enum class Need { Energy = 5, Comfort = 6, Hunger = 7, Hygiene = 8, Bladder = 9, Room = 13, Social = 14, Fun = 15 };
bool SimNeed(int neighborId, Need need, int* value);

// A Sim's mood, -100 (miserable) .. 100 (elated); false when unknown.
bool SimMood(int neighborId, int* mood);
// The family panel's mood meter: -5 (five red bars) .. 5 (five green bars).
int MoodBars(int mood);

// Skills as the job subpanel shows them: slot 0..5 = cooking, mechanical, charisma, body, logic,
// creativity. Points 0..1000; the panel draws one bar per 100.
bool SkillPoints(int neighborId, int slot, int* points);
// The points the next promotion asks for in a job panel skill (slot 0..5), 0 when the Sim has them.
bool SkillNeeded(int neighborId, int slot, int* points);
// Slots of the pets' skills subpanel: kPetSkillSlot + 0..2 = housebroken, tricks, obedience.
constexpr int kPetSkillSlot = 100;
std::vector<Ptr> PetSkillButtons(Ptr petPanel);  // index = slot - kPetSkillSlot
std::vector<Ptr> JobPanelSkillButtons(Ptr jobPanel);  // index = slot
// Job, pay, performance, family friends needed for the next promotion. Their captions hold the
// values ("Decano de universidad", "$700", "Excelente", "Necesarios 9") once the panel is drawn.
std::vector<Ptr> JobPanelInfoButtons(Ptr jobPanel);

// A Sim's personality, 0..10 per trait, in the game's order: neat, outgoing, active, playful,
// nice (person data 7, 6, 3, 5, 2).
constexpr int kTraitCount = 5;
bool Personality(int neighborId, int out[kTraitCount]);

// A personality trait widget (cWinPersonality): the trait's points 0..10 for the Sim it shows.
bool TraitPoints(Ptr trait, int* points);

// The trait's hover popup for its current points: "Ordenado" and what that means (UTF-8).
bool TraitHelp(Ptr trait, std::string* title, std::string* text);

// An interest widget (cWinInterest): points 0..10.
int InterestPoints(Ptr interest);
int InterestNumber(Ptr interest);  // 0 travel .. 18 romance (Live.iff STR# 142 entry + 1)

// An inventory item (cWinGift): its name and what its hover popup says (UTF-8).
std::string InventoryItemName(Ptr gift);
std::string InventoryItemDescription(Ptr gift);
int InventoryItemCount(Ptr gift);

// Live mode family panel (cWinPeople): the portrait buttons, visible or not.
std::vector<Ptr> FamilyMemberButtons(Ptr peoplePanel);
Ptr NeedsBox(Ptr peoplePanel);
// The subpanel toggles in the game's order: Estado de ánimo, Relaciones, Empleo, Casa,
// Personalidad, Interés, Inventario.
std::vector<Ptr> SubpanelButtons(Ptr peoplePanel);
// One of the two halves of the mood meter (plain widgets titled "Grado de humor" on the panel).
bool IsMoodMeter(Ptr w);

// A card on the relationships subpanel (cWinRelationship); the tooltip names the Sim.
struct Relationship {
    int daily = 0;     // -100..100
    int lifetime = 0;  // -100..100
    // Only from a card (ReadRelationship): its smiley, heart and deep heart, and its arrows.
    bool isFriend = false, crush = false, love = false;
    int change = 0;    // -5..5, 0 steady
};
Relationship ReadRelationship(Ptr card);
// How one Sim feels about another, by neighbor ids (the card's values, without the panel).
bool SimRelationship(int fromId, int toId, Relationship* out);

// Need meters (cWinMotive); the caption is the need's name.
int MotiveChange(Ptr motive);  // the arrows over the bar: -5 (falling fast) .. 5, 0 steady
int MotiveValue(Ptr motive);          // -100 (empty) .. 100 (full)
std::string MotiveHelp(Ptr motive);   // the game's explanation of the need, UTF-8

}  // namespace game
