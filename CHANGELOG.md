# Changelog

## 0.1.11
- If the game freezes while the mod is running, FrontierDog.log now says where it stopped: which part of the mod and
  which game code. Nothing changes in the game itself (to find a freeze by the Saint Denis dog trader, Nexus 18.12
  essadonut, not reproduced here).

## 0.1.10
- AutoAttack=0: if the dog goes for a person on its own, it is called off at once and runs back to you, or sits down
  again if you told it to stay. Sic 'em still works.

## 0.1.9
- A dog sent home while you are in camp stays there and lies down as one of the home dogs. It used to run off, and the
  camp put down a second copy of it beside the first (Nexus 05.12 terpyrips: «my dog keeps getting cloned at camp»;
  reproduced 11.12: 4 dogs instead of 3).
- AutoAttack=0 now also turns off the game's own «help the leader» reaction to threats, and a dog guarding your horse
  only barks at a stranger by it instead of going for him (Nexus 10.12 kolala033).
- Every time the dog goes for someone, FrontierDog.log says who it was, what they were doing, and what sent the dog:
  one of the mod's rules or the game itself. Someone the dog actually bit is logged too.
- The logs of the last 5 game runs are kept: FrontierDog.log is this run, FrontierDog.1.log the one before, up to
  FrontierDog.4.log (there used to be only FrontierDog.log.old).

## 0.1.8
- While Arthur rides, the dog runs at the horse's side without stopping. It used to catch up, stand still at the horse and
  fall 13-18 m back at a trot before it sprinted again.
- A whistle or Stay no longer disturbs a dog lying wounded (from afar a whistle could bring it over still wounded).

## 0.1.7
- A dog killed outright (a headshot, an explosion, several men at once) goes down wounded first, like after any other hit:
  a reviver can still save it. ProtectFromInstantDeath=1 still makes explosions and headshots harmless to it.

## 0.1.6
- A revived dog stays on its feet. The game gives a revived animal 100 health whatever its maximum, which since 0.1.2 is
  below the mark where the mod calls a dog wounded: 8 seconds later it was down again, and the reviver was gone.
- Heal shows for any hurt dog (below 70 % health), not only a limping one, and comes before Feed (both are on one button).
  It also takes an opened bottle of horse medicine and Arthur's own Health Cure.
- A whistle no longer disturbs a dog lying wounded.

## 0.1.5
- "Sic 'em" no longer stops showing after a minute or two of aiming at new people and animals (Nexus 27.11 RsLeon). The
  game only ever added our button to the prompt group of each new target and never took it out of the old ones; after
  enough targets it showed on none of the new ones (window 27.11: after 46 targets the game showed it on 0 of 13 locks on
  passers-by; with the fix, after 24 targets, on 13 of 13 - the same passer-by included). Every button of the mod that follows changing targets
  (passers-by, strays, the card, the stable hand) now leaves the old target's group first.
- Praise: Arthur says "good girl" lines to a female dog and "good boy" ones to a male (his lines for patting a horse,
  by the dog's sex from its record - a husky looks male whatever it is), a different one each time (Nexus 26.11
  StupidWorm: always "Hello, boy", the same line). Follow, Stay and "Sic 'em" lines vary the same way.

## 0.1.4
- Strays stay outdoors: they no longer appear inside buildings, a begging or tagging-along mutt waits at the door when
  Arthur goes in, and one that still ends up indoors is sent back out and is gone once out of view (a dog cannot open a
  closed door) - Nexus 26.11. A mutt sent back to its spot walks there on the paths and only then wanders about it.
  Strays=0 in FrontierDog.ini turns them off (the line is in the shipped ini now).

## 0.1.3
- Every breed has its strong side now: the Australian Shepherd gets Stamina 5, the Bluetick Nose 5, the Chesapeake
  Strength 5 and the Labrador Trainability 5 (still 16 points in all). Dogs you own catch up when the game loads.
- The bond grows the dog: +1 to its weakest stat below 4 at bond level 2 and +1 at level 3 (below 3 for an Ailing dog) -
  a raised pedigree or street-hardened dog has 18 points, a standard one 14. The level-up notice says what grew; dogs
  already bonded get their points when the game loads.
- Praise is Arthur's words now (the game's own line for greeting a dog), from afar and from the saddle, with a happy
  bark back; up close on foot only the game's own Pet (Praise used to play the same patting, so the two did one thing
  twice - Nexus 23.11). A praise right after a deed (fetch, herbs, a fight) gives more bond.
- Telegram for a dog only through the post office clerk (not anywhere within 12 m of the office), and only when the
  game shows nothing on our buttons there; the campfire and telegram prompts show the price ($5–15 by distance).
- «Other» on the delivery prompts is «Another dog»; the passer-by message is offered only on foot (from the saddle a
  lone «Other» showed).
- «Pelt onto the horse» no longer covers the game's own stow: it is gone within 6 m of the horse, and it does not come
  while another prompt holds its button (25.11: by the horse Arthur could not put the pelt on himself).
- "Sic 'em" and defending last while the target is alive and within 80 m of you (up to a minute; it was a flat 20 s,
  then the dog was called back from a live target - Nexus 24.11), and a dog that drops the fight is sent again. The log
  says why "Sic 'em" is not offered on someone you aim at (a rider, a horse, another dog, the gang, indoors, too far).
- The courier keeps to the roads: on the map he waits for the road network to load instead of cutting across country,
  and the real rider follows the road until the last 40 m. His marker stays the whole way, also on the passer-by
  carrying the message.

## 0.1.2 (24.11.2026)
- Talk to the dog trader: walk up to him and press «Talk». Your dog's papers lie on the left — a sheet of the
  game's own map paper with its breed drawn from the game's satchel, its stats, traits, skills, bond and health, the
  trader's price, his signature and the society's seal when the dog has papers — and the trader talks on the right:
  train, show the dogs for sale (each with its own papers), papers, the vet, a name tag, his price for your dog,
  bring a dog from home. Up/down and Enter or the number keys, Backspace/«So long» to leave; on a pad the game's
  Select/Back. `TraderTalk=0` in the ini brings back the old prompt list.
- The Blackwater dog trader stood inside the stable, where walking up to him started the game's own stable menu
  (reported on Nexus): a yard spot under a roof now moves out into the open, as one inside a building already did.
- The inspect card no longer runs off its frame when a dog has many traits (reported on Nexus): page 2 measures
  itself, long descriptions wrap, and when traits and skills do not fit the skills go to a page 3.
- The dog stands up for you on its own (asked for on Nexus): it goes for the nearest man or animal fighting you within
  30 m, never lawmen, and a timid dog (Courage 1-2) only barks at them — the Shiba goes in from Courage 2 (`habit.defend_min_courage` in Breeds.dat). `AutoAttack=0` in the ini turns it off.
- Collars are gone: the only collar the game draws sat too big on some coats (asked about on Nexus).
- «Pelt onto the horse» comes up as soon as Arthur carries a pelt, among his own prompts — no aiming at the dog, which
  may be up to 30 m away (`pelt.give_range`); the old prompt on the dog is gone, one button. With three pelts already on
  the horse a note says there is no room instead.
- A pelt the dog puts on the horse can be sold now (his play 24.11: drawn on the horse, but the trapper saw none): the
  trapper and the butcher sell out of the horse's inventory, which the dog never filled — the pelt now goes into the
  inventory as well as into the horse's pelt stack (the pelt's own item, as the game records one Arthur stows), and
  pelts an older version left on the horse only as a picture are added to its inventory when the game loads; the stack holds three, a fourth stays beside the horse with a note instead of replacing one.
- The «send a message to camp» prompt is offered only to a «Stranger» — a random passer-by the game made by itself (his
  play 24.11: at a sawmill the foreman asking for help with wolves showed our «Other» where the game's «Accept» should
  be, and the job could not be taken). Never on people a script made or with a role or a map marker (job givers,
  bounties, other mods' NPCs), and our buttons never take another prompt's place: when the game or another mod already
  shows a prompt on one of them for that person, ours do not come at all (`message.population_types`,
  `message.settle_ms` in Companion.dat).
- A wounded dog waiting for a reviver can no longer be finished off (his play 24.11: down in a shoot-out with lawmen,
  dead 38 s later instead of waiting its 15 minutes): while down it is undamageable (bullets no longer hurt it) and
  its health sits on a big buffer topped up every frame, so damage applied by other scripts (bleeding, damage mods) can
  no longer finish it either; a reviver brings its real health back (half of it). A dog's death writes its cause to
  the log. Checked in game 24.11: down, hit for 1000 and 5000 by script and shot for 300 — alive; revived at 460/920.
- «Find herbs» no longer leads to a plain bush: of the 39 plant models found near the herbs on 17.11 only the 21 whose
  hash is a herb's own name stay (ginseng, burdock, thyme, oregano, wild mint, berries, mushrooms, …), and the online
  map's spots (in single player often nothing there) are off unless `herbs.map_spots=1` in Companion.dat.
- Brush shows much sooner: once the coat is a little dirty (about 10 minutes outdoors) instead of after 40 minutes,
  and a dirty dog's Brush is no longer pushed out of a full prompt list. A quick brush gives a little bond, a dirty
  coat the full 5.
- `DogPricePercent=100` in FrontierDog.ini: the price of the dogs for sale in percent, for economy mods (asked for on
  Nexus); what the trader pays for your dog follows it.
- Twice the health: 800 / 960 / 1120 by bond level (was 400 / 480 / 560). In play one shot was enough to put the dog
  down wounded (his logs: 3 of 3 times it went down, none killed outright). Headshots and explosions still kill unless
  ProtectFromInstantDeath=1.
- Health also follows the dog's own Strength: ×0.7 / 0.85 / 1 / 1.15 / 1.3 for Strength 1-5 (`health.strength` in
  Companion.dat), so at bond 2 a Shiba has 816 and a Husky 1248; an Ailing dog has a quarter less, now also after a
  bond level-up (it used to get the full amount back then).
- The dog keeps up with your horse: while you ride and it is more than 8 m behind, it sprints after you at once (it
  used to trot and run only from 25 m) and 1.5 times faster; stuck or left more than 60 m behind, it comes after you
  out of view (follow.* in Companion.dat). Test rides 22.11 at the gallop: 2-15 m behind most of the way, up to ~50 m
  after a snag on a climb (was 80-120 m).
- Big pelts no longer fall off the horse: an old fix-up took every pelt that was not in the pelt stack off the
  horse, and the game always lays big pelts that way.
- "Send word to camp" is offered to passers-by outdoors only: at a bartender it took a place in his menu (and seemed
  to hide the canteen refill of RDR2 Care Overhaul).

## 0.1.1 (22.11.2026)
- At a camp Arthur set up, "Send for a dog" now sits in the game's camp panel next to Sleep, Craft and Leave. Before,
  it showed as a separate prompt that took the whole camp panel away, so you could not sleep or fast travel there
  (reported on Nexus). It shows only at your own camp fire now, not at every seat.
- `Invincible=1` in FrontierDog.ini: nothing hurts the dog, so it never goes down wounded (asked for on Nexus).
  Checked in game: bullets do no damage. Damage another mod deals straight from a script gets through the game's
  protection; the mod tops the health up at once, but one such hit bigger than the dog's health still kills it.

## 0.1.0 (in development)
- Foundation: natives generator, invoker, build with a generated ScriptHookRDR2 import library.
