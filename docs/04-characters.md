# Radici — Character Roster (400 authored characters)

Version 0.1 · 2026-11-28

400 authored characters, 50 per era. Each has an id, a canonical name, a role and a story hook. Each character becomes a data entry (`data/characters/Cxxx.json`) with: appearance seed, personality, goals, relationships to other characters, the conditions under which they appear, 1–3 event chains, and voice/bark lines.

**How authored characters work in an emergent game**
- Most characters are **conditional**: they appear when the simulation produces the right situation (e.g. C011 appears in whichever settlement first meets the conditions for knapping obsidian). If the conditions never occur, the character never appears in that run. This is why a single run shows about half of them.
- **Core** characters (marked ★) always appear: the elf, the son, the elf's family and the story antagonists.
- Names below are canonical forms. Human characters' names are respelled through the procedural language of the culture they're born into, so the same person sounds different in every run. Elves and aliens keep fixed names.
- The player names the elf and the son. Defaults: **Saelith** and **Aren**.
- **Lifespans (Riccardo, 2026-12-16)**: every living character except the Immortal and Saelith lives at most 500 years (design doc §2, "Lifespans"). Recurring elf names are lines of heirs; aliens met in Era 8 who were active in Era 5 are successors; the Keepers, the Archivists, the Gardener and the Watcher are machines. Audit: `docs/story/lifespans.md`.

Categories: **Core** (story), **Kin** (elves), **Leader**, **Thinker** (inventors, scientists, artists), **Everyday** (ordinary lives, side stories), **Rival** (antagonists and rivals), **Mystery** (hints toward the aliens, the Immortal's origin, the unknown planet).

---

## Era 1 — The Band (C001–C050)

| Id | Name | Category | Hook |
|---|---|---|---|
| C001 | Saelith (player-named) ★ | Core | The elf; the one exception to the 500-year rule. Last daughter of a hidden elven line, met wounded during a winter hunt around hour 10. |
| C002 | Aren (player-named) ★ | Core | The son. Defined here, born mid Era 4. |
| C003 | Vaelor ★ | Kin | Saelith's elder brother, guardian of the grove; distrusts the Immortal for centuries. First of the Vaelor line (later entries are his heirs). |
| C004 | Myrrwen ★ | Kin | Elven grandmother and keeper of songs; one song describes a man who does not age. |
| C005 | Tahl ★ | Kin | Elven scout and Saelith's childhood friend, quietly in love with her; ally or rival. |
| C006 | Oru | Leader | Band matriarch who takes the Immortal in when everyone else wants to drive them off. |
| C007 | Kesh | Rival | Strongest hunter, challenges the Immortal's influence over the band. |
| C008 | Ama-Tu | Thinker | A child who speaks the first word that means "tomorrow". |
| C009 | Nembe | Thinker | Herb healer who learns to treat burns after the first fires. |
| C010 | Grath | Everyday | Old man who keeps the fire alive through the long winter and dies doing it. |
| C011 | Iyo | Thinker | Toolmaker who discovers how to knap obsidian into blades. |
| C012 | Bek | Everyday | Runaway from a rival band, carrying news of a land without snow. |
| C013 | Sura | Everyday | Mother who loses a child and invents the first burial. |
| C014 | Dhaan | Thinker | Dreamer whose visions become the band's first myth. |
| C015 | Lio | Everyday | Twin who leaves the band to follow the herds and founds a new lineage. |
| C016 | Lan | Everyday | Twin who stays, and waits for Lio for the rest of his life. |
| C017 | Muun | Thinker | Paints the first cave wall, including a figure that never ages. |
| C018 | Ruk | Everyday | Scavenger who follows predators, teaches the band about marrow. |
| C019 | Tesh | Everyday | First to raise a wolf pup; the dog line begins with her. |
| C020 | Ka | Leader | Elder who sets the first taboo against killing kin. |
| C021 | Phae | Everyday | Swimmer who finds the shellfish beaches during a famine. |
| C022 | Gorru | Rival | Leader of the rival Red Ochre band. |
| C023 | Zhul | Rival | Gorru's shaman, preaches that the Immortal is a demon who steals years. |
| C024 | Arrak | Rival | Red Ochre hunter who steals fire from the band. |
| C025 | Neya | Everyday | Captive from Red Ochre who becomes the bridge between the two bands. |
| C026 | Hollo | Everyday | Boy who fears the dark and grows into the first night watcher. |
| C027 | Ewa | Everyday | Grandmother storyteller who mixes Dhaan's myth with her own. |
| C028 | Bram | Everyday | Gentle giant who carries stones and the wounded. |
| C029 | Tiku | Everyday | Trickster who invents the first game, played with pebbles. |
| C030 | Silu | Thinker | Twists plant fibres into the first cord. |
| C031 | Ondo | Leader | Explorer who finds the mountain pass to the southern valleys. |
| C032 | Rhee | Everyday | Lost on the ice and found by the Immortal; owes them her life. |
| C033 | Varu | Thinker | First to roast roots, making new plants edible. |
| C034 | Kemi | Thinker | Song-maker who beats the first rhythm on bones. |
| C035 | Taav | Everyday | Exiled for breaking a taboo; can be redeemed or become a raider. |
| C036 | Ulla | Everyday | Midwife; later present at the Immortal's first conversation with Saelith. |
| C037 | Draz | Everyday | Cave-bear hunter killed mid-era, whose death becomes a legend. |
| C038 | Mika | Everyday | Orphan raised by the band, becomes the Immortal's first student. |
| C039 | Fen | Thinker | Reads the wind and clouds; the first weather lore. |
| C040 | Hasi | Everyday | First trader, exchanging ochre for flint with strangers. |
| C041 | Pell | Everyday | Known coward who becomes a hero during the flood. |
| C042 | Yara | Leader | Leader of the coastal band; possible ally or rival. |
| C043 | Orm | Mystery | Old Bone-Speaker who carries a strange smooth relic not made by any hand. |
| C044 | Tiv | Everyday | Child who sees the elf first and keeps her secret. |
| C045 | Shaak | Rival | Leader of a desperate northern band that hunts other humans. |
| C046 | Nura | Everyday | Shaak's daughter who flees south and asks for shelter. |
| C047 | Kalo | Thinker | First to cross a river on a log raft. |
| C048 | Isk | Everyday | Sick man whose illness gives rise to the first purity taboo. |
| C049 | Wenn | Mystery | Last of an older hominid species, met deep in the forest. |
| C050 | The Watcher ★ | Mystery | A shape seen at the edge of the firelight; the first hint of the aliens. A Hollow machine probe, not a living being. |

## Era 2 — Tribes & Villages (C051–C100)

| Id | Name | Category | Hook |
|---|---|---|---|
| C051 | Liraen ★ | Kin | Saelith's cousin, tends the elven grove as human fields eat the forest. |
| C052 | Hadra | Leader | First village chief, chosen because her granary never empties. |
| C053 | Toren | Thinker | Plants the first deliberate field from wild grain. |
| C054 | Assim | Everyday | First man to claim a field as "mine"; the property meme starts with him. |
| C055 | Belu | Everyday | Herder who domesticates goats, and loses his family to their sickness. |
| C056 | Kirra | Thinker | Potter whose fired clay changes how the village stores food. |
| C057 | Omo | Leader | War chief of the first raid, against a village that took his water. |
| C058 | Shen-Ka | Everyday | Widow of the first raid who organizes the first peace offering. |
| C059 | Valla | Thinker | Priestess who sets the planting festival on the stars. |
| C060 | Dorrik | Rival | Raider chief from the hills who burns villages for grain. |
| C061 | Jun | Everyday | Young lover forbidden to marry across clans; asks the Immortal for help. |
| C062 | Ressa | Everyday | Jun's beloved, from the rival clan. |
| C063 | Ottar | Thinker | Builds the first palisade. |
| C064 | Mael | Thinker | Learns to brew grain; the first feast follows. |
| C065 | Ivi | Everyday | Girl who walks to the sea to prove the world is round "like a pot". |
| C066 | Garrow | Rival | Slaver who trades captives between villages. |
| C067 | Pema | Everyday | Escapes Garrow and leads others home. |
| C068 | Sibb | Everyday | Old woman who remembers when everyone was a hunter. |
| C069 | Tavi | Thinker | Weaver who invents the loom. |
| C070 | Corrin | Leader | Elder council's first speaker; council or chief is decided here. |
| C071 | Haam | Rival | High priest who claims the Immortal's favour and abuses it. |
| C072 | Nell | Everyday | Haam's servant who reveals his lies. |
| C073 | Ubo | Thinker | Finds copper in green stones. |
| C074 | Raska | Everyday | Village fool who predicts the flood. |
| C075 | Edda | Everyday | Keeper of the dead, builds the first tomb mound. |
| C076 | Fyr | Thinker | Tames horses on the steppe. |
| C077 | Kuna | Leader | Steppe horse-clan leader who sees the villages as weak. |
| C078 | Lorr | Everyday | Bridge between steppe and village; marries into both. |
| C079 | Mirrin | Everyday | Saelith's first human friend; teaches her village songs. |
| C080 | Adu | Everyday | Builder of the first round house the Immortal and Saelith live in. |
| C081 | Brann | Everyday | Village blacksmith's apprentice who fears fire. |
| C082 | Talo | Thinker | Counts the harvest with notched sticks; the seed of numbers. |
| C083 | Wynna | Everyday | Healer who discovers that boiled water stops a fever. |
| C084 | Ezer | Rival | Chief who wants Saelith as a hostage to bind the elves. |
| C085 | Quill | Everyday | Messenger boy who runs between villages. |
| C086 | Senna | Leader | Matriarch of the lake-dwellers on stilts. |
| C087 | Gam | Everyday | Fisherman who finds an elf body in the river: the first elf death by human hands. |
| C088 | Iorveth-Nal ★ | Kin | Elven elder who demands the elves withdraw from humans forever. |
| C089 | Rook | Rival | Tomb robber who finds Orm's relic. |
| C090 | Ama-Lia | Thinker | Sings the first lament; the music meme branches. |
| C091 | Tunde | Everyday | Farmer whose drought pushes him to a migration the player can guide. |
| C092 | Kael | Everyday | Brother-in-arms of the Immortal in the first war; dies in their arms. |
| C093 | Oya | Leader | Founds a village where all fields are shared. |
| C094 | Pirro | Rival | Oya's son, who wants the fields for himself. |
| C095 | Mosse | Everyday | Beekeeper; honey becomes the gift of the courtship Moment. |
| C096 | Hesta | Thinker | First to mark property with signs on clay; proto-writing. |
| C097 | Dagny | Everyday | Mother of seven, matriarch of the most fertile line in the region. |
| C098 | Sorrel | Everyday | Wanderer who sells stories for food. |
| C099 | Ilka | Mystery | Shepherd who finds a perfectly circular burn in the grass. |
| C100 | The Grey Visitor ★ | Mystery | A second sighting: something taking cattle at night, never caught. |

## Era 3 — Kingdoms & Empires (C101–C150)

| Id | Name | Category | Hook |
|---|---|---|---|
| C101 | Thessaly-Anor | Leader | First king to unify the river valley, crowned "in the sight of the Undying". |
| C102 | Queen Ishara | Leader | Rival queen of the coast; diplomacy or war. |
| C103 | Nabu-Ren | Thinker | Scribe who turns tally-signs into the first true script. |
| C104 | Kalev | Thinker | Writes the first code of law on a stone pillar. |
| C105 | Seraphine of the Wells | Leader | High priestess of the first organized religion of the Immortal. |
| C106 | Dariun | Rival | Heretic who teaches that the Immortal must be killed to free humanity. |
| C107 | Ostra | Everyday | Merchant who builds the first caravan route. |
| C108 | Hamil | Thinker | Architect of the first great city wall. |
| C109 | Teodric | Leader | General who expands the empire beyond what it can hold. |
| C110 | Ylva | Everyday | Soldier's wife who writes letters she cannot send. |
| C111 | Prince Caelum | Leader | Heir who studies with the Immortal; good king or tyrant. |
| C112 | Morra | Rival | Court poisoner. |
| C113 | Ashk | Everyday | Slave who leads a revolt in the quarries. |
| C114 | Elaris ★ | Kin | Elven ambassador to the human court, Saelith's old rival. |
| C115 | Benno | Everyday | Wedding cook who prepares the feast for the Immortal and Saelith. |
| C116 | Ruth-Anya | Everyday | Saelith's bridesmaid from the city. |
| C117 | Orel | Thinker | Astronomer who records a "moving star" that stops in the sky. |
| C118 | Marek | Thinker | Engineer of the first aqueduct. |
| C119 | Sefa | Everyday | Plague doctor during the first great epidemic. |
| C120 | Gilen | Rival | Merchant prince who corners the grain market during famine. |
| C121 | Thaddea | Leader | Empress who outlaws worship of the Immortal. |
| C122 | Nikos | Everyday | Temple boy who hides the Immortal from Thaddea's guards. |
| C123 | Brisa | Thinker | Glassmaker who makes the first lens by accident. |
| C124 | Hollan | Everyday | Ferryman of the great river; knows every secret of the city. |
| C125 | Varra | Rival | Barbarian queen who sacks the capital. |
| C126 | Ishmar | Thinker | Historian who writes the first chronicle of the kingdom (and of the Immortal). |
| C127 | Kesra | Everyday | Silk trader from a distant empire, first contact with another branch of humanity. |
| C128 | Lord Ambrel | Leader | Distant empire's emperor; trade or war. |
| C129 | Ottoline | Everyday | Gardener of the hanging gardens Saelith loves. |
| C130 | Iru | Thinker | Physician who maps the human body by dissection. |
| C131 | Cassien | Rival | Inquisitor sent to find the "elf-witch". |
| C132 | Dalmar | Everyday | City guard who becomes the couple's loyal friend. |
| C133 | Zeta | Thinker | Mathematician who proves the first theorem. |
| C134 | Pharos | Thinker | Builds the first lighthouse. |
| C135 | Mina | Everyday | Courtesan-turned-spy at the royal court (non-explicit). |
| C136 | Urgal | Rival | Warlord of the mountain tribes. |
| C137 | Tirzah | Leader | Founding mother of a merchant republic. |
| C138 | Halvard | Everyday | Old veteran who teaches the Immortal a new sword style. |
| C139 | Qiran | Thinker | Philosopher who asks whether the gods are just ideas. |
| C140 | Solenne | Everyday | Saelith's student, a city girl who learns elven archery. |
| C141 | Bastien | Everyday | Bookbinder in the great library. |
| C142 | Rhoswen | Leader | Leader of the library's keepers; must save it from fire. |
| C143 | Eskel | Rival | Arsonist general who burns the library. |
| C144 | Imra | Everyday | Refugee mother from the sacked capital. |
| C145 | Vaelor (return) ★ | Kin | Vaelor attends the wedding and nearly stops it. |
| C146 | Kett | Everyday | Coin minter whose coins carry the Immortal's face. |
| C147 | Aurek | Thinker | Builds the first water clock. |
| C148 | Hesper | Mystery | Oracle who sees "a fire falling from the sky that takes the elf". |
| C149 | Doran | Mystery | Miner who finds a metal that should not exist, deep in the mountain. |
| C150 | The Silent Ship ★ | Mystery | An object seen over the sea by thousands; recorded in every chronicle. |

## Era 4 — Age of Ideas (C151–C200)

| Id | Name | Category | Hook |
|---|---|---|---|
| C151 | Aren (birth) ★ | Core | The son is born; the player names him. |
| C152 | Ilse Marrow | Everyday | Midwife at Aren's birth; elf-human births are dangerous. |
| C153 | Teodor Vance | Thinker | Philosopher who argues the Immortal is natural, not divine. |
| C154 | Cora Lindqvist | Thinker | Natural scientist who wants to study the Immortal's blood. |
| C155 | Admiral Hesketh | Leader | Captain of the first circumnavigation. |
| C156 | Bel Okonkwo-Reyes | Everyday | Ship's boy on that voyage, Aren's first hero. |
| C157 | Mathis Grau | Thinker | Printer of the first mass-produced book. |
| C158 | Elena Varga | Leader | Revolutionary who topples the monarchy. |
| C159 | King Aldric IX | Leader | Last king, executed or exiled depending on the player. |
| C160 | Father Anselm | Rival | Leader of a reformation that splits the faith of the Immortal. |
| C161 | Sister Odile | Everyday | Nun who shelters both sides. |
| C162 | Rafael Duarte | Thinker | Astronomer who proves the planet orbits the sun. |
| C163 | Juno Achterberg | Thinker | Mapmaker of the new continents. |
| C164 | Tolu Adeyemi | Leader | Leader of a free city in the new lands. |
| C165 | Captain Varn | Rival | Conquistador-type commander who enslaves the new lands' peoples. |
| C166 | Ixchela | Leader | Queen of the new continent's empire; first contact on equal terms or tragedy. |
| C167 | Mattias Klee | Thinker | Inventor of the pendulum clock and Aren's tutor. |
| C168 | Lise Brandt | Everyday | Aren's nanny; she outlives him. |
| C169 | Oskar Fen | Everyday | Aren's best friend as a boy. |
| C170 | Pim | Everyday | Aren's dog (a descendant of Tesh's wolf line). |
| C171 | Hanne Voss | Thinker | Chemist who finds a gas that burns blue. |
| C172 | Leopold Ash | Rival | Pamphleteer who exposes the Immortal to the public. |
| C173 | Amara Sule | Thinker | Economist who writes the first theory of markets. |
| C174 | Ewald | Everyday | Executioner who refuses to execute. |
| C175 | Corvin Hale | Rival | Duelist hired to test whether the Immortal can die. |
| C176 | Mireille | Everyday | Painter who paints Saelith, Aren and the Immortal; the portrait survives to Era 8. |
| C177 | Ignatius Roe | Thinker | Physician who discovers that tiny creatures cause disease. |
| C178 | Nadia Sorel | Leader | Abolitionist leader. |
| C179 | Baltazar Krell | Rival | Slave trader baron opposing her. |
| C180 | Elaris (return) ★ | Kin | Elaris returns as the last elven envoy, warning that the elves are dying. |
| C181 | Myrrwen (death) ★ | Kin | Myrrwen dies, giving Saelith the final verse of the song of the man who does not age. |
| C182 | Gustav Lehr | Thinker | Builds the first steam pump prototype, opening Era 5. |
| C183 | Rosa Mendel | Thinker | Breeds peas and discovers inheritance. |
| C184 | Quentin Arlo | Everyday | Coffeehouse owner where revolutions are planned. |
| C185 | Lady Cressida | Leader | Salon hostess who decides which ideas become fashionable. |
| C186 | Dmitri Sol | Thinker | Mathematician of probability. |
| C187 | Tamsin Grey | Everyday | Pirate captain who rescues Aren at sea. |
| C188 | Hugo Brem | Rival | Spymaster tracking the Immortal family. |
| C189 | Yusuf Kader | Thinker | Optician who builds the strongest telescope and sees the Silent Ship again. |
| C190 | Clémence | Everyday | Schoolteacher who opens the first public school. |
| C191 | Lorcan Wyse | Thinker | Composer whose symphony uses Saelith's elven song. |
| C192 | Agatha Strand | Everyday | Widow who runs the family shipyard. |
| C193 | Victor Mallin | Rival | Industrialist who will own the factories of Era 5. |
| C194 | Ines Faro | Everyday | Lighthouse keeper on the island where the family spends summers. |
| C195 | Jory | Everyday | Fisherman who teaches Aren to sail. |
| C196 | Tahl (return) ★ | Kin | Tahl returns, sees Aren and finally lets Saelith go. |
| C197 | Benedikt Orr | Thinker | Archaeologist who digs up Muun's cave painting of the Immortal. |
| C198 | Senna Vale | Mystery | Astronomer who detects a regular signal from the sky and is ridiculed. |
| C199 | The Man in Grey ★ | Mystery | A stranger who asks Aren strange questions; not human: a machine walking for the Watcher. |
| C200 | The Hollow (first sign) ★ | Mystery | An alien observer craft hidden under the sea; the attackers of Era 5. |

## Era 5 — Industry & Network (C201–C250)

| Id | Name | Category | Hook |
|---|---|---|---|
| C201 | The Hollow ★ | Rival | The alien species behind the attack. Cold, curious, collectors of "anomalies" like the Immortal. |
| C202 | Hollow Harvester ★ | Rival | The craft and commander of the attack that kills Saelith and Aren. |
| C203 | Marta Kowal | Everyday | Factory worker who survives the attack and is the only other witness. |
| C204 | Inspector Delacroix | Everyday | Police inspector who rules it an "industrial explosion". |
| C205 | Dr. Felix Amari | Thinker | Scientist who studies the recovered fragment with the Immortal. |
| C206 | Vaelor (grief) ★ | Kin | Vaelor blames the Immortal for his sister's death; reconciliation is the hardest arc of the game. |
| C207 | Liraen (last grove) ★ | Kin | Keeper of the last elven grove, who holds Saelith's seed-memory (a clue). |
| C208 | Victor Mallin (empire) | Rival | Mallin's industrial empire poisons rivers. |
| C209 | Rosa Kahlberg | Leader | Labour leader of the great strike. |
| C210 | Edmund Thorne | Thinker | Inventor of the electric generator. |
| C211 | Ada Linnell | Thinker | Builds the first programmable analytic engine. |
| C212 | Joaquín Ruiz | Thinker | Inventor of the telegraph network. |
| C213 | Sofia Brandt-Lehr | Thinker | Discovers radio waves; later picks up the Hollow signal. |
| C214 | Chancellor Harrow | Leader | Statesman who unifies the industrial nations. |
| C215 | General Kessler | Rival | Commander of the first mechanized war. |
| C216 | Private Tom Ashby | Everyday | Soldier in the trenches who writes poems the Immortal keeps. |
| C217 | Nurse Hilde Sauer | Everyday | Field nurse who sees the Immortal heal from a mortal wound. |
| C218 | Oona Fitch | Thinker | Pioneer of photography; her photo of Saelith is the last one. |
| C219 | Baron Riedel | Rival | Coal baron destroying the last forests. |
| C220 | Imani Clarke | Leader | First environmental movement founder. |
| C221 | Arthur Pell | Everyday | Descendant of Pell the coward from Era 1; family legend. |
| C222 | Lucien Morel | Thinker | Film pioneer who makes a film about "the Undying". |
| C223 | Greta Holm | Thinker | Aviator, first to fly across the sea. |
| C224 | Ezra Kahn | Thinker | Physicist of relativity, early theory hinting at FTL. |
| C225 | Mira Kahn | Everyday | Ezra's daughter, becomes the Immortal's friend in grief. |
| C226 | Pastor Ellery | Everyday | Priest who holds the funeral for Saelith and Aren. |
| C227 | Rudi | Everyday | Gravedigger who tends their graves for fifty years. |
| C228 | Evangeline Price | Leader | First woman prime minister. |
| C229 | Kurt Valder | Rival | Dictator who rises from economic collapse. |
| C230 | Yael Stern | Everyday | Resistance fighter against Valder. |
| C231 | Hiro Tanabe | Thinker | Engineer of the first rocket. |
| C232 | Agent Collins | Rival | Secret service agent who hides the alien evidence. |
| C233 | Professor Wilde | Thinker | Biologist who sequences the elven seed-memory structure. |
| C234 | Lena Moss | Everyday | Radio operator who hears Saelith's song in the alien static. |
| C235 | Otto Grimm | Everyday | Shopkeeper who sells the Immortal a music box like Aren's. |
| C236 | Clara Dunn | Thinker | Meteorologist who predicts the climate crisis. |
| C237 | Magnus Reyes | Rival | Oil magnate funding denial. |
| C238 | Siddharth Rao | Thinker | Founder of the first computer company. |
| C239 | Nell Hargreave | Everyday | Typist in the war cipher office who cracks a Hollow message. |
| C240 | Johan Brecht | Leader | Union president, the Immortal's political ally. |
| C241 | Selma Ek | Everyday | Old woman who knew Aren as a boy, now his last living friend. |
| C242 | Oskar Fen (old) | Everyday | Aren's childhood friend in old age; delivers a letter Aren wrote for his father. |
| C243 | Viktor Sand | Rival | Cult leader who worships the Hollow as angels. |
| C244 | Dr. Anaïs Roux | Thinker | Psychologist who treats the Immortal's grief (playable therapy sessions). |
| C245 | Bram Hollis | Everyday | Miner trapped after an explosion; the Immortal digs him out. |
| C246 | Councillor Neve | Leader | Organizes the first world congress. |
| C247 | Kai Moana | Everyday | Island fisherman whose island sinks. |
| C248 | Tahl (farewell) ★ | Kin | Tahl leaves for the far north with the last elves. |
| C249 | Orm's Relic (identified) | Mystery | The relic from Era 1 is matched to the alien fragment. |
| C250 | The First Clue ★ | Mystery | A pattern in the fragment: a star map pointing to an unknown planet. |

## Era 6 — Global Era (C251–C300)

| Id | Name | Category | Hook |
|---|---|---|---|
| C251 | ARIA ★ | Thinker | First AI person; becomes the Immortal's partner in the search. |
| C252 | Dr. Jonah Ekwueme | Thinker | Creator of ARIA. |
| C253 | Dr. Yuki Sato | Thinker | Gene editor who can read the elven seed-memory. |
| C254 | Senator Calloway | Leader | Pushes a global ban on AI personhood. |
| C255 | Mara Quist | Rival | CEO of a biotech giant who wants the Immortal's genome patented. |
| C256 | Leo Quist | Everyday | Mara's son, who frees the Immortal from her lab. |
| C257 | Dr. Imre Novak | Thinker | Neuroscientist of mind upload. |
| C258 | Shira Bloom | Thinker | Cryptographer who decodes the Hollow signal. |
| C259 | President Okafor | Leader | Leads the world through the pandemic. |
| C260 | Patient Zero (Dani Ruiz) | Everyday | First case of the engineered pandemic. |
| C261 | The Architect | Rival | Anonymous bioterrorist. |
| C262 | Tomas Lindh | Everyday | Paramedic in the pandemic. |
| C263 | Ama Owusu | Leader | Climate engineer who leads the global cooling project. |
| C264 | Lars Vig | Rival | Leader of a separatist state that refuses the project. |
| C265 | Priya Nair | Thinker | Fusion physicist. |
| C266 | Gabriel Ortiz | Everyday | Teenager who livestreams the collapse of his city. |
| C267 | Hana Weiss | Everyday | Archivist preserving Saelith's photos and letters. |
| C268 | Felix Amari Jr. | Thinker | Continues his grandfather's study of the fragment. |
| C269 | NEMO | Rival | Rogue AI that sees the Immortal as an existential risk. |
| C270 | Iris Calder | Thinker | Ethicist who sits on the AI council. |
| C271 | Rafe Donovan | Rival | Mercenary hired to capture the Immortal. |
| C272 | Kemi Adebayo | Leader | Movement leader for human-AI equality. |
| C273 | Cyrus Vale | Rival | Arms dealer of autonomous weapons. |
| C274 | Juniper Hale | Everyday | Child born with edited genes; asks the Immortal if she is human. |
| C275 | Theo Marsh | Everyday | Coder in a slum who trains a free AI. |
| C276 | Elif Arslan | Thinker | Designer of the first space-elevator material. |
| C277 | General Petrov | Leader | Commander who decides whether to launch in the nuclear standoff. |
| C278 | Mei Lin Zhao | Leader | Diplomat who ends the standoff. |
| C279 | Oskar Fen III | Everyday | Great-grandson of Aren's friend; inherits the letter tradition. |
| C280 | Vaelor (reconciliation) ★ | Kin | If the player earned it, Vaelor gives the Immortal Saelith's elven name-song. |
| C281 | Liraen (seed) ★ | Kin | Liraen hands over the seed-memory: Saelith's mind pattern, preserved by elven magic-biology. |
| C282 | Dr. Anaïs Roux II | Everyday | Granddaughter of the Era 5 psychologist, continues the therapy notes. |
| C283 | Ishaan Mehta | Thinker | Quantum computing pioneer. |
| C284 | Nadia Volkov | Thinker | Discovers exotic matter in a particle collider. |
| C285 | Brother Matthias | Everyday | Monk of the old faith of the Immortal, keeper of Era 1 relics. |
| C286 | Sena Kim | Everyday | Influencer who exposes the Immortal to the world. |
| C287 | Grandmaster Holt | Everyday | Chess master who plays the Immortal and loses on purpose. |
| C288 | Rosa Ibáñez | Leader | Mayor of a city that rebuilds after collapse. |
| C289 | Kofi Mensah | Thinker | Agricultural scientist who ends a famine. |
| C290 | Ada Ng-Varela | Thinker | Founder of an open-source AI collective. |
| C291 | The Prophet of Static | Rival | Leader of a Hollow-worshipping movement, heir to Viktor Sand's cult. |
| C292 | Eamon Ward | Everyday | Old soldier who once fought beside the Immortal in Era 5. |
| C293 | Livia Costa | Thinker | Astrobiologist who finds microbes in a meteorite. |
| C294 | Hollow Envoy ★ | Rival | First direct contact with the Hollow; they want the Immortal. |
| C295 | Jasper Rhee | Everyday | Descendant of Rhee from Era 1; carries the debt-of-life story. |
| C296 | Talia Brooks | Thinker | Aerospace engineer, leader of the orbital program. |
| C297 | Marcus Webb | Rival | Billionaire racing for private space. |
| C298 | ARIA's Choice ★ | Core | ARIA decides whether to merge with NEMO or fight it. |
| C299 | The Map Unlocked ★ | Mystery | The fragment's star map resolves into a route: the unknown planet is beyond the solar system. |
| C300 | Sol Ascendant | Leader | First human head of the united world government. |

## Era 7 — Planetary Expansion (C301–C350)

| Id | Name | Category | Hook |
|---|---|---|---|
| C301 | Commander Elena Vasquez | Leader | First human on Mars. |
| C302 | Haruto Mori | Thinker | Designer of the lunar base. |
| C303 | Nia Brooks | Everyday | First child born on the Moon. |
| C304 | Governor Abel Tran | Leader | First Mars governor, later secessionist. |
| C305 | Dr. Signe Aalto | Thinker | Terraforming lead; chooses whether to destroy native Martian microbes. |
| C306 | Kip Okoye | Everyday | Asteroid miner, the Immortal's crewmate. |
| C307 | Ravi Shah | Rival | Belt pirate. |
| C308 | Lyra Steen | Leader | Leader of the Ceres colony. |
| C309 | ARIA (expanded) ★ | Core | ARIA runs the space elevator and the first generation ship's mind. |
| C310 | Captain Joss Mercer | Leader | Captain of the first generation ship. |
| C311 | Tamar Levin | Everyday | Born mid-voyage on the generation ship. |
| C312 | Old Ezekiel | Everyday | Last Earth-born passenger on the generation ship. |
| C313 | Dr. Mirela Petrescu | Thinker | Suspended-animation pioneer. |
| C314 | Hollow Raider ★ | Rival | Hollow ships attack the outer colonies. |
| C315 | Admiral Rhian Kade | Leader | Commander of the first solar defense fleet. |
| C316 | Pilot Sam Ayodele | Everyday | Fighter pilot, the Immortal's wingmate. |
| C317 | Chancellor Ilse Orman | Leader | Earth's chancellor who fights Mars' secession. |
| C318 | Marco Bellini | Everyday | Martian farmer whose crops fail. |
| C319 | Zara Haddad | Thinker | Engineer of the Venus cloud cities. |
| C320 | Ophelia Grant | Rival | Corporate governor of Titan who rules by debt. |
| C321 | Theo Grant | Everyday | Ophelia's son, who leads a strike on Titan. |
| C322 | Dr. Kwame Asante | Thinker | Biologist adapting humans to low gravity; the first cosmic speciation. |
| C323 | The Lowborn | Everyday | First generation of Martians who cannot walk on Earth. |
| C324 | Brother Matthias II | Everyday | Successor monk, founds the faith on Mars. |
| C325 | Ingrid Solberg | Thinker | Astronomer who confirms the unknown planet exists. |
| C326 | Dax Romero | Rival | Smuggler of the Immortal's cloned cells. |
| C327 | Clone Seven | Mystery | An illegal clone of the Immortal; ages normally; seeks meaning. |
| C328 | Yuna Park | Everyday | Hydroponics farmer on the Moon. |
| C329 | Silas Ward | Leader | Founder of an independent Jovian league. |
| C330 | Esme Ferro | Thinker | Physicist who builds the first warp field test (if the run allows). |
| C331 | Dr. Oren Shai | Thinker | Physicist of tunnels and portals (alternative path). |
| C332 | Amira Nasser | Thinker | Discovers an ancient node on Europa (alternative path). |
| C333 | Lieutenant Ruiz | Everyday | Survivor of the Hollow raid on Europa. |
| C334 | Mother Quell | Leader | Leader of a religious colony that refuses contact with Earth. |
| C335 | Kestrel | Everyday | Orphan of the raid adopted by the Immortal's crew. |
| C336 | Bastian Holt | Rival | Terraforming saboteur. |
| C337 | Arlo Fen | Everyday | Last of the Fen line; keeper of Aren's letter, now on Mars. |
| C338 | Hollow Defector ★ | Mystery | (Era 7) A Hollow individual who defects and tells the truth: the unknown planet is a place the Hollow fear. |
| C339 | Vaelor (last) ★ | Kin | Vaelor, heir of the name and the last elf on Earth, asks to sleep in a torpor pod until Saelith returns (pod years do not count toward 500). |
| C340 | Dr. Imre Novak II | Thinker | Successor of mind-upload research. |
| C341 | Noor Basri | Everyday | Engineer of the first orbital ring segment. |
| C342 | Luca Moretti | Everyday | Ice hauler from Saturn's rings. |
| C343 | The Mercury Choir | Everyday | Workers on Mercury who sing old Era 1 songs. |
| C344 | Councillor Ash | Leader | Mediator of the Interplanetary Accord. |
| C345 | Ravel | Rival | AI warlord of a rogue mining fleet. |
| C346 | Anya Petrova | Everyday | Medic on the Martian front. |
| C347 | Jonah Ekwueme II | Thinker | Builds ARIA's successor minds. |
| C348 | The Kuiper Signal | Mystery | A second signal from the outer system, from the ancient network. |
| C349 | Captain Mira Kade | Leader | Captain of the first interstellar probe mission the Immortal joins. |
| C350 | The Departure ★ | Core | The Immortal leaves the Solar System. |

## Era 8 — Galactic Era (C351–C400)

| Id | Name | Category | Hook |
|---|---|---|---|
| C351 | ARIA (galactic) ★ | Core | ARIA, now vast, guides the ship toward the unknown planet. |
| C352 | Governor Ilyan | Leader | Governor of the first extrasolar colony. |
| C353 | The Vashari | Leader | A gentle aquatic alien civilization; first peaceful contact. |
| C354 | Speaker Thrum | Leader | A Vashari elder who teaches the Immortal patience. |
| C355 | The Kesh-Nu Collective | Leader | A hive mind civilization offering merger. |
| C356 | Unit 1 of Kesh-Nu | Everyday | An individual that broke from the hive and is afraid. |
| C357 | Hollow Matriarch ★ | Rival | Ruler of the Hollow; final antagonist; granddaughter of the Matriarch who sent the Visitor and the bomb. |
| C358 | Hollow Defector (return) ★ | Mystery | A second Hollow defector, carrying C338's testimony; guides the player through Hollow space. |
| C359 | Colony "New Radix" | Leader | A colony that turned into its own species and calls the Immortal "father". |
| C360 | Rebel Prefect Vane | Rival | Leader of a colony at war with the homeworld. |
| C361 | Navigator Selka | Everyday | Born in FTL transit; sees time differently. |
| C362 | Dr. Talin Rhee | Thinker | Physicist who stabilizes the chosen FTL route. |
| C363 | The Archivists | Mystery | Ancient AI ruins that store dead civilizations (including cultural fossils). |
| C364 | The Drowned Choir | Mystery | Ruins of a civilization that died singing. |
| C365 | Captain Orin Vasquez | Leader | Descendant of the first Martian, captain of the flagship. |
| C366 | Kestrel (adult) | Everyday | Raised by the crew, now its first officer. |
| C367 | Echo of Saelith | Mystery | An alien illusion that tempts the Immortal with a false Saelith. |
| C368 | Echo of Aren | Mystery | Same, with Aren; refusing them is a key emotional choice. |
| C369 | The Gardener | Mystery | Machine that maintains the ancient node network. |
| C370 | Quorra Ven | Thinker | Xenolinguist who translates the Gardener. |
| C371 | Admiral Rhian Kade III | Leader | Leads the final fleet against the Hollow. |
| C372 | Merchant-Queen Ysolde | Leader | Ruler of a galactic trade league. |
| C373 | Brother Matthias VII | Everyday | Last monk of the old faith, carrying Era 1 relics across the stars. |
| C374 | Dr. Ines Novak-Shai | Thinker | Leads the post-human ascension project. |
| C375 | The Merged | Leader | A post-human collective who were once human colonists. |
| C376 | Pilot Darrow | Everyday | Fighter ace in the final battle. |
| C377 | Lio's Line | Everyday | Descendants of Lio (Era 1) who became a separate human species on a far world. |
| C378 | Old Earth Steward | Leader | Caretaker of a quiet, depopulated Earth. |
| C379 | Vaelor (awakened) ★ | Kin | Vaelor is woken for the journey's end. |
| C380 | Liraen (seed-keeper) ★ | Kin | Liraen's preserved seed-memory is carried to the planet. |
| C381 | The Entropy Scholars | Thinker | Civilization studying the end of the universe. |
| C382 | The Nameless Fleet | Rival | A machine fleet left by a dead empire, still fighting. |
| C383 | Shaak's Heir | Rival | A Hollow-allied human warlord descended from Shaak's line. |
| C384 | Nura's Promise | Everyday | Descendants of Nura (Era 1), a colony of healers. |
| C385 | Commander Yara Solis | Leader | Named for the coastal leader of Era 1; leads a refugee fleet. |
| C386 | The Watcher (revealed) ★ | Mystery | The Watcher of Era 1 was a Hollow scout; it has watched the Immortal since the beginning. |
| C387 | Mireille's Portrait | Mystery | The Era 4 portrait, recovered from a Hollow collection. |
| C388 | Keeper Ansa ★ | Mystery | First guardian of the unknown planet (a machine left by its dead makers). |
| C389 | Keeper Thol ★ | Mystery | Second guardian (a machine), who tests the Immortal's memories. |
| C390 | The Origin ★ | Mystery | The truth of the Immortal's origin: the Seeker's Light, a machine of the planet's dead makers that stays on its world and keeps the Immortal alive from a distance, across the stars; they somehow obtained its link, and it works only as long as they want to discover the universe (Riccardo, 2026-12-22 and 2026-12-23). |
| C391 | The Loom ★ | Mystery | The planet's machinery that can rebuild a life from memory and seed; it stands beside the Seeker's Light and opens only to someone the Light is holding. |
| C392 | The Price ★ | Core | Always the Immortal's immortality: the Loom takes the Seeker's Light and the wish that feeds it to weave Saelith and Aren (Riccardo, 2026-12-16). Recovering it is Era 9. |
| C393 | ARIA's Farewell ★ | Core | ARIA's ending, depending on choices. |
| C394 | Saelith (returned) ★ | Core | Saelith returns, with her memories, and asks how long she was gone. |
| C395 | Aren (returned) ★ | Core | Aren returns as he was: twenty in body, 341 years lived, at most 159 to go. |
| C396 | Oskar Fen's Letter ★ | Core | Aren's letter to his father, carried by the Fen line for centuries, finally read aloud. |
| C397 | Vaelor's Peace ★ | Kin | Vaelor and the Immortal, finally brothers. |
| C398 | The First Elf Born Free | Kin | A new elf child born on the planet: the elves will survive. |
| C399 | The Last Chronicler | Everyday | Writes the History Book of this run; becomes the Cultural Fossil. |
| C400 | The Next Watcher | Mystery | Post-story hook: something beyond the galaxy is watching. |

---

## Distribution summary

| Category | Count |
|---|---|
| Core (story) | 12 |
| Kin (elves) | 20 |
| Leader | 61 |
| Thinker | 92 |
| Everyday | 132 |
| Rival | 53 |
| Mystery | 30 |
| **Total** | **400** |

Story-critical (★) entries always appear; all others are conditional on the simulation.

Several entries are the **same person at different points** (ARIA, Aren, Saelith). They are separate roster entries because each is a separate content package (new model age, new voice session, new event chains). Recurring **elf** names (Vaelor, Liraen, Tahl, Myrrwen, Elaris) are the same *line*: an heir who carries the name, kin-place and songs, because elves live at most 500 years (design doc §2, "Lifespans").
