---
title: Sims-saavutettavuuden käyttöopas
lang: fi
toc-title: Sisällys
---

Sims-saavutettavuus tekee The Sims Legacy Collectionista pelattavan pelkällä ruudunlukijalla ja
näppäimistöllä. Se lukee jokaisen näkymän, valintaikkunan ja paneelin ruudunlukijasi kautta
(NVDA, JAWS, Lukija ja muut), antaa liikkua niissä samoilla näppäimillä kaikkialla ja lisää
työkalut, joita sokea pelaaja tarvitsee: luettelon tontin esineistä, talon kartan, kertojan sille,
minkä peli vain näyttää, paikat, joihin huonekalut mahtuvat, sekä kohdistimen seinien ja huoneiden
rakentamiseen.

Tämä käyttöopas avautuu pelissä näppäimillä **Control+Vaihto+F1**, pelin kielellä. **Control+F1**
kertoo sen näkymän näppäimet, jossa olet.

## Aloitus

1. Suorita asennusohjelma tai kopioi `version.dll` ja kansio `SimsAccess` pelin kansioon
   (siihen, jossa on `Sims.exe`).
2. Käynnistä ruudunlukija ja sen jälkeen The Sims Legacy Collection Steamista.
3. Kun peli-ikkuna aukeaa, kuulet "Sims-saavutettavuus ladattu". Peli alkaa naapurustonäkymästä.

Modi puhuu pelin kielellä. Vaihda kieli Steamissa: pelin Ominaisuudet, Yleiset, Kieli. Modi puhuu
englantia, ranskaa, saksaa, italiaa, espanjaa, hollantia, tanskaa, ruotsia, norjaa, suomea,
Brasilian portugalia, japania, puolaa, yksinkertaistettua ja perinteistä kiinaa, thaita ja koreaa.

Modi toimii pelin nykyisen Steam-version kanssa. Jos peli päivittyy ja modi sanoo "pelin versiota
ei tueta", asenna modin seuraava versio.

## Liikkuminen: samat näppäimet kaikkialla

Jokainen näkymä, valintaikkuna, paneeli ja tila toimii samalla tavalla. Liikut **ryhmien**
kehässä (valintaikkunan painikkeet, tarpeet, perhe, tavaraluettelo...). Ryhmässä on **kohteita**,
ja jotkin kohteet avaavat syvemmän **tason**.

| Näppäin | Mitä se tekee |
|---|---|
| Sarkain, Vaihto+Sarkain | Seuraava tai edellinen ryhmä. Ensin kerrotaan ryhmän nimi ja kohteiden määrä. |
| Nuoli ylös, nuoli alas (tai nuoli vasemmalle, nuoli oikealle) | Ryhmän edellinen tai seuraava kohde. Osto- ja rakennustilan luetteloissa nuoli vasemmalle ja nuoli oikealle kääntävät sen sijaan sivua. |
| Home, End | Ryhmän ensimmäinen tai viimeinen kohde. |
| Enter | Aktivoi kohteen. Tasolla (tontin esineiden laji tai huone) avaa sen. |
| Välilyönti | Aktivoi, paitsi tontilla, jossa välilyönti on pelin "seuraava simi" -näppäin. |
| Askelpalautin | Takaisin ylemmälle tasolle. |
| R | Sano kohde uudelleen ryhmänsä kanssa. |
| Escape | Sulkee toimintovalikon; muuten pelin oma Escape. |
| Alt+kirjain | Seuraava ryhmä, jonka nimi alkaa sillä kirjaimella. |
| Control+F1 | Sen näkymän näppäimet, jossa olet. |
| Control+Vaihto+F1 | Tämä käyttöopas. |

Säätimet kertovat nimensä jälkeen, mitä ne ovat, kuten ruudunlukija: "Tallenna, painike",
"Ääniasetukset, välilehti, valittu", "Automaattinen keskitys, valintaruutu, valittu", "Äänet,
liukusäädin, 8, enintään 10", "Maaston tarkkuus, valitsin, Kor.".

- **Liukusäätimet, valitsimet ja luonteen palkit**: nuoli vasemmalle ja nuoli oikealle (tai Page
  Up ja Page Down) muuttavat arvoa. Enter vain sanoo sen uudelleen.
- **Valintaruudut**: Enter valitsee ja poistaa valinnan.
- **Tekstikentät** (perheen ja simien nimet, taustatarinat): siirry kenttään nuolilla ja kirjoita.
  Jokainen kirjain toistetaan, ja Askelpalautin kertoo, minkä se poistaa. Nuoli vasemmalle, nuoli
  oikealle, Home, End ja Delete liikkuvat kentässä. Kun tekstikenttä on näkyvissä, kirjaimet,
  välilyönti ja R kirjoittavat.
- **Pois käytöstä olevat säätimet** sanovat "ei käytettävissä", eikä niitä aktivoida.

Jokaisen näkymän viimeinen ryhmä on **modin ohje**: sen painikkeet kertovat näkymän näppäimet
(kuten Control+F1) ja avaavat tämän käyttöoppaan (kuten Control+Vaihto+F1). Kun peli käynnistyy,
modi sanoo molemmat näppäimet "Sims-saavutettavuus ladattu" -ilmoituksen jälkeen.

## Lisää luettavaa: tarkastelupuskurit

Kaikki ei mahdu yhteen puhuttuun riviin. Modi pitää kahta puskuria, joita voit lukea rivi
riviltä:

- **tiedot**: kaikki juuri sanotusta. Tuotteen arviot, huoneet ja kuvaus; tontin esineen
  toiminnot, huone, etäisyys ja myyntiarvo; tarpeen tai taidon selitys; säätimen työkaluvihje ja
  sen paikka ryhmässään ("3, yhteensä 12, ryhmä ohjaimet").
- **tapahtumat**: mitä tapahtui, uusin ensin: ostot, myynnit, nopeuden muutokset, valintaikkunoiden
  tekstit, jonoon lisätyt toiminnot, kaikki mitä kertoja sanoi (viimeiset 200).

| Näppäin | Mitä se tekee |
|---|---|
| Control+nuoli ylös | Seuraava rivi, syvemmälle puskuriin. |
| Control+nuoli alas | Takaisin kohti alkua. |
| Control+nuoli vasemmalle, Control+nuoli oikealle | Vaihda puskurien välillä. |

## Naapurusto

Naapurustonäkymän pääryhmä on **talot**: jokainen kertoo osoitteensa ja sen, kuka siinä asuu.
Enter talon kohdalla painaa sitä kuten napsautus, ja sen jälkeen tulevat pelin oma kortti tai
kysymykset. Talon kohdalla Control+nuoli ylös lukee sen tiedot: sen, minkä Rakenna-tilan
talon yleiskatsaus kertoisi, talon viimeisimmästä tallennuksesta (huoneet, mitä puuttuu, huoneet,
joihin ei pääse). Control+Vaihto+L sanoo kaiken kerralla.

Muissa ryhmissä ovat pelin painikkeet: perheen luominen, perhesäiliö, naapuruston numero,
asetukset, lopetus.

Talo, jossa ei ole perhettä, avautuu vain Rakenna-tilaan rajattomin rahoin; modi sanoo "ei
perhettä, rajattomasti rahaa" rahasumman sijaan.

## Perheen ja simien luominen

Kaikki näissä näkymissä on ryhmä tai kenttä:

- Kirjoita perheen nimi ja simin etunimi niiden tekstikenttiin.
- **luonne**: nuoli vasemmalle ja nuoli oikealle lisäävät tai poistavat pisteen kustakin
  ominaisuudesta ("4, enintään 10, 6 pistettä jäljellä"). Horoskooppimerkki määräytyy pisteistä.
- **ulkonäkö**: ikä, sukupuoli ja ihonväri sekä pään ja vartalon nuolet. Jokainen pää ja vartalo
  kuvaillaan ("pää 3, yhteensä 137: vaaleat hiukset, polkkatukka").
- Taustatarina on myös tekstikenttä.
- Control+Vaihto ja numero (1–9) tontilla avaavat myöhemmin simin kortin, jossa taustatarinaa voi
  muokata.

## Tontti: Pelaa-tila

Tontilla HUD on ryhmien kehä kuten mikä tahansa näkymä. Sarkain käy ne läpi tässä järjestyksessä:

1. **tila**: aika, rahat, pelin nopeus, ystävät.
2. Valitun simin **Tarpeet**, kukin prosentteina; Enter kertoo, mitä tarve tarkoittaa.
3. **perhe**: perheen simit; Enter valitsee yhden.
4. **toimintojono**: mitä valittu simi aikoo tehdä; Enter peruuttaa toiminnon.
5. **esineet lajeittain** ja **esineet huoneittain**: tontin esineet (katso alempaa).
6. **ohjaimet**, **simin paneelit** (Mieliala, Suhteet, Työ ja taidot, Luonne, Kiinnostukset,
   Talo) ja mikä tahansa avaamasi paneeli.
7. **modin ohje**.

Pelin paneelin kohteessa (tarve, taito, työ, talon arvio) Enter lukee pelin ponnahdusikkunan.

Työ kertoo työajat ja milloin kimppakyyti tulee. Jokainen taito kertoo tasonsa ja, kun ylennys vaatii enemmän, kuinka paljon: "Ruoanlaitto, 2 kymmenestä, seuraava ylennys vaatii 4". Pelin valikoissa ei ole vaihtoehtoa irtisanoutua: toistuvasti töistä poissa oleva simi saa potkut, ja sanomalehti ja tietokone tarjoavat muita töitä.

### Simien valinta ja kamera

| Näppäin | Mitä se tekee |
|---|---|
| Välilyönti | Pelin "seuraava simi": seuraava perheenjäsen valitaan ja ilmoitetaan ("Isabel, valittu, Syö"). |
| Control+1–Control+9 | Valitse perheen ensimmäinen–yhdeksäs simi. |
| Control+Vaihto+1–Control+Vaihto+9 | Avaa sen simin kortti (taustatarina). |
| Control+Vaihto+F | Kamera seuraa valittua simiä tai on vapaa. |
| Control+E | Valittu simi yhdellä rivillä: huone, mitä se tekee, kiireelliset tarpeet, mieliala. |
| Control+Vaihto+E | Miltä simi näyttää: pää ja vartalo ("pää: mustat hiukset, lyhyet; vartalo: puku, musta"). Tontin esineistä kohdistettu simi, muuten valittu. Simin tiedot (Control+nuoli ylös sen kohdalla) kertovat sen myös. |
| Control+Vaihto+A | Mitä Simin keho tekee nyt, kuvattuna pelin toistamien animaatioiden perusteella: odotusliikkeet, reaktiot ja tavat tehdä asioita, jotka tekevät pelin viehätyksen. Tontin asioista kohdistettu Sim, muuten valittu. |
| Control+T | Kertoo kellon jokaisen uuden tunnin ("kello on 14:00") tai lopettaa sen. Hyödyllinen suurimmalla nopeudella. |
| P | Tauko (pelin näppäin); modi kertoo ajan ja rahat. 1, 2, 3 asettavat nopeuden. |

Kamera seuraa valittua simiä, koska pelin äänet tulevat siitä, mitä näytöllä on. Kun selaat
tontin esineitä, kamera siirtyy kunkin luo ja palaa sen jälkeen simin luo. Se liukuu sinne hitaasti, jotta näkymä ei kiidä (asetus `camera_glide`).

Zoom ja kameran suunta sanotaan, kun ne muuttuvat (plus ja miinus zoomaavat, pilkku ja piste kääntävät näkymää), ja ne ovat myös tilarivillä: "kamera: keskinäkymä, luoteissuuntaan". Suunta on se, mitä näytön yläreuna näyttää. Modin pohjoinen ei käänny kameran mukana.

### Tontin esineet

Kaikki tontilla on kahdessa ryhmässä: **esineet lajeittain** (simit, sitten Osta-tilan luokat:
istuimet ja sängyt, tasot, kodinkoneet..., sitten muut esineet) ja **esineet huoneittain** (ensin
valitun simin huone, sitten muut, kukin kerroksineen ja kokoineen). Enter lajin tai huoneen
kohdalla luettelee sen esineet, lähin ensin, muodossa "Jääkaappi, keittiö, 6 ruutua
koillissuuntaan" valitusta simistä. Askelpalautin palaa lajeihin tai huoneisiin. Huoneiden nimet
ovat modin arvauksia sen perusteella, mitä niissä on.

Sinun ei tarvitse siirtyä sinne Sarkaimella: Page-näppäimet selaavat esineitä mistä tahansa
tontilla, Pelaa-, Osta- ja Rakenna-tilassa.

| Näppäin | Mitä se tekee |
|---|---|
| Page Down, Page Up | Viimeksi valitun lajin tai huoneen seuraava tai edellinen esine. |
| Vaihto+Page Down, Vaihto+Page Up | Seuraava tai edellinen esineiden laji. |
| Control+Page Down, Control+Page Up | Seuraava tai edellinen huone (ensimmäinen painallus: valitun simin huone). |
| Enter | Esineen toiminnot (Osta-tilassa: nosta se siirrettäväksi). Samanlaisten asioiden rivillä ("Kokoontaitettava tuoli, 4 samanlaista"): luettelee ne yksitellen, lähin ensin; Askelpalautin palaa takaisin. |
| Control+Enter | Lähetä valittu simi esineen luo. |
| Control+F | Etsi jotakin: kirjoita osa nimestä ("pu" löytää puhelimen, aksenteilla ei ole väliä). Nuoli ylös ja alas selaavat tuloksia, Enter toimii sen kanssa, Control+Enter lähettää simin sinne, Delete poistaa oven tai ikkunan, Escape palaa siihen, missä olit. |
| Delete | Ovessa tai ikkunassa, osto- tai rakennustilassa: poistaa sen ja palauttaa rahat. |

Simi tai esine, jonka yllä on yhä puhekupla, sanoo senkin ("Bella, Syö, ajattelee: nälkä"). Asia, jonka luo yksikään simi ei pääse tontin sisäänkäynniltä, sanoo "yksikään simi ei pääse sen luo".

Simien jälkeen tulee **ongelmat**: huomiota vaativat asiat, kuten rikkinäiset esineet, siivousta kaipaavat, lätäköt, roskat, tuhka, tuli ja kaikki, joiden yllä on kärpäsiä. Myös tyhjä lemmikin ruokakuppi on täällä; kaikissa luetteloissa ruokakuppi kertoo, onko siinä ruokaa. Kemiansarja (Livin' Large) kertoo juomansa vain värin mukaan, niin kuin näkevä pelaaja sen näkee, ei koskaan vaikutuksen mukaan: "sininen juoma valmis", "juomaa tehdään, 40 %" tai "ei juomaa"; valmistuva juoma ilmoitetaan. Viimeisenä tulee **ovet, ikkunat ja portaat**.

### Toimintovalikot

Enter esineen (tai simin) kohdalla avaa pelin toimintovalikon. Nuoli ylös ja nuoli alas
valitsevat, Enter suorittaa, Escape palaa tason taaksepäin tai sulkee. Kohdat, jotka päättyvät
"...", avaavat lisää vaihtoehtoja. Valittu toiminto ilmoitetaan jonoon lisätyksi ("Juttele,
jonossa"). Kun valikko on tyhjä, modi kertoo syyn ("ei toimintoja; vain lapsille: Leiki").

### Huoneet ja talo

| Näppäin | Mitä se tekee |
|---|---|
| Control+L | Huoneen pohja: koko, ovet ja ikkunat seinittäin ja minne ne johtavat; mitä kunkin seinän vieressä on, löytyy tiedot-puskurista. Se kertoo myös huoneen valon, joka vaikuttaa huoneen pisteisiin. |
| Control+Vaihto+L | Talon yleiskatsaus: kerrokset, huoneet, arviot, mitä puuttuu (WC, suihku, sängyt, jääkaappi, liesi, puhelin, palovaroitin), huoneet, joihin ei pääse, esineet, joiden luo kukaan ei pääse, pimeät tai epämieluisat huoneet. |

### Talon kartta

**Control+M** ottaa kartan käyttöön: kohdistin kulkee talossa ruutu kerrallaan valitusta simistä
alkaen. Jokainen askel soittaa äänen lattialle ja jokaiselle ympärillä olevalle seinälle,
aidalle, ovelle tai ikkunalle.

| Näppäin | Mitä se tekee |
|---|---|
| Nuolinäppäimet | Yksi ruutu; Vaihdon kanssa viisi. Kertoo, mitä siinä on ja mihin suuntaan se on käännetty, huoneen ja kerroksen kun ne vaihtuvat, seinät, aidat, kaiteet, ovet ja ikkunat sivuittain. Seinät, aidat ja ikkunat pysäyttävät kohdistimen; ovista se pääsee läpi. Huoneen mukana tulee sen valo ("valo 64 %": ikkunat ja lamput; ulkona päivänvalo), joka vaikuttaa huoneen pisteisiin. |
| Alt+Nuolinäppäimet | Sama, seinien läpi. |
| Pilkku, piste | Mitä kukin askel kertoo: kaiken, vain esineet, vain lattiat (nimeltä, "Vaalea graniittilaatta"), vain seinät, vain huoneet. |
| Home | Takaisin valittuun simiin. |
| Control+Vaihto+Page Up, Page Down | Ylempi tai alempi kerros. |
| Enter | Siinä olevan asian toimintovalikko (pöydällä tai työpöydällä oleva asia ennen pöytää: tietokone, ei sen työpöytä). |
| Control+Enter | Lähetä valittu simi sinne. |
| Page Down, Page Up (ja Vaihto, Control) | Tontin esineet kuten aina; kartta siirtyy kuhunkin. |
| R | Kaikki ruudusta. Control+L huoneen pohja. |
| Escape tai Control+M | Poistu kartasta. |

### Kertoja

Peli näyttää monet asiat vain kuvina. Modi sanoo ne niiden tapahtuessa ja tallentaa ne
tapahtumat-puskuriin:

- **Puhekuplat** simien ja esineiden yllä: "Bella ajattelee: nälkä", "Mortimer huutaa: rakko",
  "Bella puhuu aiheesta Avaruusoliot", aihe, josta toinen simi ei pidä ("..., ei kiinnosta"), "suhde
  huononee" ja "Roska-astia: kärpäset".
- **Tukitut reitit**: "Bella ei pääse ohi: Tuoli on tiellä".
- **Vieraat**, jotka saapuvat ja lähtevät, aaveet, murtovaras, Viikatemies, pizzalähetti,
  kimppakyyti ja koulubussi (mikä auto tööttää).
- **Viedyt tavarat**, jotka ulosottomies tai murtovaras vie, arvoineen; saapuvat **laskut**.
- **Perheen seuranta**: mitä valittu simi alkaa tehdä, sinun käskystäsi tai omasta aloitteestaan
  ("Cris, omasta aloitteesta: Istu"), milloin se lopettaa tai keskeyttää ("Cris jätti kesken: Istu, tilalle Paniikki; se odottaa
  jonossa"), huoneen vaihdokset, laskevat tarpeet, punaiseksi muuttuva mieliala, päivän
  suhdemuutokset ("Marisa ja Cris: +8, nyt 28"; pelin suhdepaneeli näyttää myös nämä luvut) sekä
  maksetut tai saadut rahat Osta-tilan ulkopuolella.
- **Matkat**: minne saavuit, ja "taas kotona".

**Control+N** muuttaa sitä, kuinka paljon puhutaan: kaikki, vain varoitukset tai pois. Puhumatta
jääneet rivit menevät silti tapahtumat-puskuriin.

**Control+Vaihto+N** valitsee, kenen keskustelut kerrotaan (mitä simit sanovat, niiden sosiaaliset
toiminnot ja niiden tuomat suhdemuutokset): kaikki, jotka puhuvat perheesi kanssa (alussa), kaikki
tontilla, vain perheesi tai ei kenenkään.

Ääniä, jotka voit kuulla (puhelin, ovikello, hälytykset), ei ilmoiteta.

Toisen simin kanssa tehdyt toiminnot nimeävät hänet, aloitti ne kuka tahansa: "Homer: Tervehdi, kanssa: Elvira".

### Ohjevinkit ja harjoituspeli

Kun pelin ohjejärjestelmällä on vinkki odottamassa, modi sanoo "ohjejärjestelmän vinkki
saatavilla: Control+H lukee sen". **Control+H** avaa sen: vinkki luetaan, tai modi kertoo, mihin
pelin punainen nuoli osoittaa.

Ensimmäisen naapuruston talossa 7 on pelin harjoituspeli. Jokainen vaihe luetaan pelin tekstin
näppäimistöversiona ("Katso sitä lähempää painamalla Siirry lähemmäs -painiketta: Sarkain ryhmään
ohjaimet, nuolinäppäimet kohtaan Siirry lähemmäs, Enter"), ja sen jälkeen kerrotaan, mihin nuoli
osoittaa. Jokaisen vaiheen voi suorittaa näppäimistöllä. Harjoituspelin aikana ensimmäinen Escape
varoittaa; toinen Escape neljän sekunnin sisällä lopettaa sen.

### Pizza ja muut palvelut

Tilaa palveluja puhelimen toiminnoilla. Pizzalähettiä on tervehdittävä: kun hän saapuu, siirry
ryhmään esineet lajeittain, simit, nuoli alas hänen kohdalleen, Enter, Tervehdi. Jos kukaan ei
tervehdi häntä, hän lähtee pizzan kanssa ja rahat palautetaan.

### Makin' Magicin loitsukirja

Loitsukirja aukeaa kirjan omalla toiminnolla, kun simillä on MagiCo-taikasauva (sauvalaturi antaa sellaisen). Sivulla on neljä loitsua, kukin yksi kohde: sen kolme ainesosaa ja sitten, onko valitulla simillä ne mukanaan ("Bobilla on ne kaikki" tai mitkä vielä puuttuvat ja kuinka monta). Enter loitsun kohdalla lukee sen nimen ja mitä se tekee; loitsu, jota kukaan ei ole vielä tehnyt, pysyy tuntemattomana, kunnes se tehdään kerran. Keittokirja toimii samalla tavalla resepteillä.

## Osta-tila

F2 avaa Osta-tilan. Tavaraluettelon luokat ovat välilehtiä ja tuotteet painikkeita: jokainen tuote
kertoo nimensä, hintansa, tärkeimmät arvionsa ja kuvauksensa, ja tiedot-puskurissa ovat kaikki sen
arviot ja huoneet, joihin se on tarkoitettu. Kun liikut sivun viimeisen tuotteen ohi, sivu
kääntyy. Jokainen tuote kertoo myös kokonsa ruutuina, pidempi sivu ensin ("2 kertaa 1 ruutua"). Raha sanotaan simoleoneina, pelin valuuttana.

| Näppäin | Mitä se tekee |
|---|---|
| Control+R | Rajaa luettelo yhdenlaisen huoneen tuotteisiin (keittiö, kylpyhuone, makuuhuone, olohuone, ruokailuhuone, työhuone, ulkona) tai kaikkiin. |
| Control+F | Etsi koko luettelosta, kaikista ryhmistä kerralla: kirjoita osa tuotteen nimestä. Nuoli ylös ja alas selaavat tuloksia (kukin kertoo ryhmänsä), Enter aloittaa sijoittamisen, Escape palaa takaisin. Control+F uudelleen etsii sen sijaan tontilta (siirtääksesi tai myydäksesi jotakin), samalla tekstillä. |
| Askelpalautin | Luettelon "Takaisin". |
| Nuoli vasemmalle, nuoli oikealle | Luettelon edellinen tai seuraava sivu; ylös ja alas käyvät tuote kerrallaan. |
| Enter tuotteen kohdalla | Aloita sen sijoittaminen. |

F2 uudelleen ostotilassa järjestää luettelon huoneittain, ja vielä kerran tyypeittäin.

### Esineen sijoittaminen

Kun pidät esinettä, modi on jo löytänyt paikat, joihin se mahtuu **ja joissa sitä voi käyttää**
(pelin sijoitustarkistus, huoneen seinät ja ovet, tila, jonka simit tarvitsevat käyttääkseen
sitä). Paikka kertoo huoneensa, minkä vieressä se on ja mihin suuntaan se on käännetty.

| Näppäin | Mitä se tekee |
|---|---|
| Page Down, Page Up (tai Sarkain) | Paikat, parhaat ensin. |
| Control+Page Down, Control+Page Up | Huoneet, joissa on paikkoja. |
| Vaihto+Page Down, Vaihto+Page Up (tai pilkku, piste) | Muut suunnat samassa paikassa. |
| Control+Vaihto+Page Down, Page Up | Tontin esineiden vieressä, lähin ensin. |
| Nuolinäppäimet | Siirrä sitä sen sijaan ruutu kerrallaan (Vaihto: viisi); kertoo, mahtuuko se ja mihin se törmää. Seinät, aidat ja ikkunat pysäyttävät sen; ovista se pääsee läpi. |
| Alt+Nuolinäppäimet | Sama, seinien läpi. |
| Enter | Osta se siihen (tai laske se alas siirrettäessä). |
| Escape | Peruuta (siirretty esine palaa paikalleen). |
| Delete | Myy pidetty esine; hyvitys kerrotaan. |
| R | Sano paikka uudelleen. |

Kun esine ei mahdu siihen, mihin nuolet sen vievät, rivi päättyy siihen, mikä toimisi: suunta,
jossa se mahtuu samaan ruutuun ("mahtuu käännettynä, etupuoli eteläsuuntaan"), muuten lähin
ruutu, johon se mahtuu ("lähin paikka johon mahtuu 1 ruutu länsisuuntaan, etupuoli
pohjoissuuntaan"). Usean ruudun esineestä ensimmäinen nuoli ja jokainen käännös kertovat, missä
osassa kohdistin on ja minne loput ulottuvat ("kohdistin sen pohjoisreunalla, se ulottuu 1
ruutu eteläsuuntaan"); paikan tiedoissa on sama.

Tiedot-puskurissa ovat paikan ruutu ja paikat, jotka peli hylkäsi, syineen.

Istuimen paikoista tulevat ensin ne, joissa jotakin käytetään istuen eikä sillä vielä ole istuinta:
"etelään päin, istumapaikka kohteelle Tietokone". Kun esine on asetettu, modi kertoo, miten sitä
käytetään: "istumapaikka kohteelle Tietokone", "käyttöpaikka: Toimistotuoli", "simit pääsevät sen
luo" tai "yksikään simi ei pääse sen luo".

### Siirtäminen ja myyminen

Osta-tilassa siirry Page Downilla tontin esineeseen ja paina Enter: se nostetaan ja sama paikkojen
luettelo tulee esiin, alkaen huoneesta, josta se tuli. Ensimmäinen nuoli vie kohdistimen siihen,
missä se oli. Samanlaiset esineet luetellaan yksi kerrallaan, ja viimeisin ostos sanoo
"juuri ostettu".

## Rakenna-tila

F3 avaa Rakenna-tilan. Sen työkalut ovat välilehtiä ja niiden tyylit tuotteita. Talon
yleiskatsaus luetaan, kun siirryt Rakenna-tilaan (Control+Vaihto+L toistaa sen).

Työkalun painaminen vie sen malleihin, omaan ryhmäänsä työkalun nimellä; Tab palaa työkaluihin. Kädessäsi ei ole mitään, ennen kuin painat Enteriä mallin kohdalla.

### Rakennuskohdistin

Enter seinä- tai aitatyylin kohdalla käynnistää rakennuskohdistimen valitun simin kohdalta. Se
liikkuu ruutujen välisissä kulmissa.

| Näppäin | Mitä se tekee |
|---|---|
| Nuolinäppäimet | Yksi kulma; Vaihdon kanssa viisi. Kertoo, missä se on, mitkä seinät kohtaavat siinä ja mitä siinä on. |
| Välilyönti | Merkitse alku. Sen jälkeen kohdistin kertoo etäisyyden alusta ja mitä Enter rakentaisi ja mitä se maksaa. |
| Enter | Rakenna seinä alusta kohdistimeen. |
| Vaihto+Enter | Rakenna huoneen neljä seinää alun ja kohdistimen väliin. |
| Control+Enter tai Delete | Poista seiniä. |
| pilkku, piste | Valitse valmis huonekoko. |
| Insert | Rakenna valmis huone niin, että sen luoteiskulma on kohdistimessa. |
| Sarkain, Vaihto+Sarkain (tai Control+Page Down, Page Up) | Hyppää seuraavaan tai edelliseen huoneeseen. |
| Page Up, Page Down | Ylempi tai alempi kerros. |
| Home | Takaisin valittuun simiin. |
| R | Kaikki: vapaa tila joka suuntaan, huone. |
| Control+Z, Control+Y | Kumoa tai tee uudelleen viimeisin muutos, kaikkialla rakennustilassa; raha kerrotaan. |
| Escape | Poistu kohdistimesta. |

Ennen rakentamista modi tarkistaa uudet seinät. Jos ne sulkisivat simin sisään, estäisivät pääsyn
esineen luo, sulkisivat oven tai erottaisivat osan tontista, modi kertoo sen, ja toinen Enter
rakentaa silti.

### Lattiat, tapetit, uima-altaat ja maasto

Jokaisella näistä työkaluista on sama kohdistin ruuduilla (nuolinäppäimet, Vaihto viidelle, Home,
R, Escape; Control+F1 kertoo yksityiskohdat):

- **Lattiat**: Enter päällystää ruudun tai suorakulmion Välilyönnillä merkitystä alusta;
  Vaihto+Enter koko huoneen; Control+Enter poistaa.
- **Tapetit**: Enter tapetoi kohdistimen alla olevan huoneen jokaisen seinän; Control+Enter
  poistaa tapetin.
- **Uima-altaat**: Välilyönti merkitsee kulman, Enter kaivaa; modi varoittaa ennen kuin vesi
  erottaa jotain. Control+Enter täyttää ruudut takaisin. Simit tarvitsevat altaan tikkaat (ne ovat
  työkalun listassa).
- **Maasto**: tasoita merkitystä ruudusta kohdistimeen tai nosta ja laske maata.

**Ruoho** käyttää samaa kohdistinta: Enter maalaa sen alla olevan ruudun.

**Lammet** ovat allastyökalun toinen tyyli, vähintään kaksi ruutua leveitä. Maan nosto- ja laskutyökaluilla Control+Enter tai Delete tekee päinvastoin. Toisen tyylin valitseminen jättää kohdistimen paikalleen.

### Ovet, ikkunat ja portaat

Ovet ja ikkunat sijoitetaan kuten huonekalut, paikkojen luettelosta: "keittiö: länsiseinässä,
johtaa tilaan ulkona, huoneen ensimmäinen ovi".

Nuolilla ovi tai ikkuna kertoo, mihin seinään se tulisi; kääntäminen valitsee seinän. Kun ovi on sijoitettu, modi kertoo, pääsevätkö simit siitä läpi tai mikä on tiellä. Muuttaaksesi sitä myöhemmin etsi se kohdasta **ovet, ikkunat ja portaat** tai painamalla Control+F: Enter nostaa sen siirrettäväksi, Delete poistaa sen (pelin Control+napsautus).

### Katto

Peli rakentaa katon itse seinien päälle, joten kohdistinta ei ole eikä mitään sijoitettavaa. Kattotyökalu valitsee vain kaltevuuden ja mallin koko talolle. Malleilla ei ole pelissä nimiä: modi kertoo niiden värin.

## Äänivihjeet

Rakennuskohdistin, sijoittaminen ja talon kartta soittavat lyhyen äänen jokaisella askeleella:
lattia, kunkin sivun seinä, aita, ovi tai ikkuna (jokainen sivu kuulostaa erilaiselta), esineet,
huoneen vaihtuminen, tontin reuna, rinteet ja se, mahtuuko esine. **Control+Vaihto+S** kytkee ne
pois ja päälle.

## Muut näppäimet

| Näppäin | Mitä se tekee |
|---|---|
| Control+Vaihto+C | Pelin huijauskonsoli. Nuoli ylös ja nuoli alas valitsevat huijauksen, kirjoittaminen lisää siihen, Enter suorittaa sen (uudelleen: toistaa), Escape sulkee. |
| Control+Vaihto+V | Korosta valittu säädin näytöllä näkevää auttajaa varten. Tontilla myös hiiren osoitin siirtyy kohdistettuun asiaan. |
| Control+Vaihto+F12 | Kytkee modin pois päältä ja takaisin päälle. Kun se on pois päältä, peli toimii kuin modia ei olisi asennettu: mitään ei puhuta ja kaikki näppäimet menevät pelille. Pelin uudelleenkäynnistys kytkee sen taas päälle. |

## Pelin omat näppäimet

Nämä ovat pelin omia ja toimivat yhä:

| Näppäin | Mitä se tekee |
|---|---|
| F1, F2, F3, F4, F5 | Pelaa, Osta, Rakenna, Kamera ja Peliasetukset. |
| P | Tauko. |
| 1, 2, 3 | Normaali, nopea, nopein nopeus. |
| pilkku, piste | Käännä näkymää. |
| plus, miinus | Lähennä ja loitonna. |
| K, E | Kyllä ja ei valintaikkunoissa. |
| Control+S | Tallenna. |

## Asetukset

Modin asetukset ovat tiedostossa `SimsAccess\SimsAccess.ini` pelin kansiossa, osiossa `[mod]`.
Asetuksia muuttavat näppäimet tallentavat ne heti.

| Asetus | Arvot |
|---|---|
| `narrator` | 2 kaikki, 1 vain varoitukset, 0 pois (Control+N). |
| `cues` | 1 äänivihjeet päällä, 0 pois (Control+Vaihto+S). |
| `cue_volume` | Äänivihjeiden voimakkuus, 0–100 (oletus 80). |
| `show_focus` | 1 korostaa valitun säätimen näytöllä (Control+Vaihto+V). |
| `social` | Kenen keskustelut kerrotaan: 3 kaikkien, 2 kaikki, jotka puhuvat perheesi kanssa, 1 perheesi, 0 ei kenenkään (Control+Vaihto+N). |
| `hours` | 1 kertoo jokaisen uuden tunnin (Control+T). |
| `camera_glide` | Kuinka kauan kamera liukuu selattavan esineen luo, millisekunteina (oletus 800; 0 pelin oma nopea 250). |

## Kun jokin menee vikaan

- **Ei puhetta lainkaan**: käynnistä ruudunlukija ennen peliä. Modin loki on
  `SimsAccess\SimsAccess.log`; lähetä se ilmoituksesi mukana.
- **"Pelin versiota ei tueta"**: peli on päivittynyt; asenna modin seuraava versio.
- **Näppäin ei tee mitään**: Control+F1 kertoo, mitkä näppäimet toimivat siellä, missä olet.

## Vielä tekemättä

Vacationin, Superstarin ja Makin' Magicin omat matkat ja näkymät eivät ole vielä kokonaan
tuettuja. Valokuva- ja kameratila sekä perhealbumi ovat pelkästään visuaalisia, ja ne on jätetty
pois.
