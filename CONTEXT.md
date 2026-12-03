# DQIX MMO

Dragon Quest IX played online: every player runs their own copy of the game, and the MMO layer lets them see, chat with, and team up with everyone else.

## Language

**Home World**:
A player's own copy of DQIX, built from their own ROM and running their own save, with its own story progress, chests and townspeople.
_Avoid_: instance, local game, client

**Ghost**:
Another player drawn in your Home World because they are on the same Map in theirs. Seen only; a Ghost can't change anything in your world.
_Avoid_: remote player, avatar, NPC

**Map**:
One DQIX location as the game itself identifies it (a town, a field, a dungeon floor). Players see each other's Ghosts per Map.
_Avoid_: zone, area, room

**Hero**:
A player's own main character from their save: name, look, vocation, level, skills and gear. It is what they bring on a Visit and what others see as their Ghost.
_Avoid_: avatar, character, toon

**Collection**:
What a Hero has collected, read from its save: its treasure maps, the item list, wardrobe, bestiary, alchemy, quests, accolades, the story and its vocations at level 99. Anyone can look at anyone's, from their Hero card; players see it as "Progress".
_Avoid_: profile, stats, achievements

**Title**:
A milestone a Hero's Collection earns (Legacy Hunter, Saviour...), ours, not the game's accolades. A Hero shows its best one on its nameplate and Hero card.
_Avoid_: badge, accolade (that is the game's own)

**Portrait**:
A Hero as last seen playing, in their outfit: a small picture the page takes of them standing in the field, shown on the Hero list. Only the page playing the Hero can change it.
_Avoid_: avatar, thumbnail, screenshot

**Hero card**:
What others see when they inspect a Hero (its Ghost's nameplate, or its name in a list; your own: your name in the party window): name, Title, vocation and level, and the way to its Collection.
_Avoid_: profile, guest card (that is Canvassing's)

**Whisper**:
A chat line to one player, wherever they are. Map chat reaches everyone in your Channel, Visit chat everyone on your Visit.
_Avoid_: DM, tell, PM

**Ask**:
Asking to visit another player's world, or inviting them to yours (the game's own "Visit another world" and "Invite friends from other worlds"). A yes takes both to the Host's Visit.
_Avoid_: party invite, friend request

**Visit**:
Up to 4 players playing together in the Host's Home World, using DQIX's own co-op, each player as their own Hero. Story progress there belongs only to the Host.
_Avoid_: session, instance, raid

**Host**:
The player whose Home World a Visit takes place in. Lets players in and presses Start.
_Avoid_: owner, server, leader

**Guest**:
A player on a Visit to the Host's Home World. Keeps what their Hero earns there.
_Avoid_: visitor, member

**Guest card**:
A Hero's record as Canvassing passes it on: name, look, records, message and maybe a treasure map. The game files it as a canvassed guest.
_Avoid_: Hero card (that is for inspecting)

**Registry**:
Every treasure map seen in a Hero's save, with its rarity tier, the first Hero to discover it and who has cleared it. A Hero is credited only for a map it held before anyone's name was on it: a map passed on by Canvassing keeps its finder.
_Avoid_: leaderboard, map database

**Canvassing**:
DQIX's tag mode at the Quester's Rest, where every Ghost there counts as a nearby player, so guest cards and treasure maps are swapped with real players.
_Avoid_: tag mode, passing

**Shadow**:
The server's own copy of a player's game, run from the same save with the inputs the player's game took: a solo game's journal, a Visit's buttons as its room relays them (every console of it). The Hero's saves are the ones the Shadow writes; a game whose memory stops matching it is caught.
_Avoid_: replay, server instance, validator

**Channel**:
One of several copies of a crowded Map's player list; you only see the Ghosts in your Channel.
_Avoid_: shard, server, instance

**Game language**:
The language a player's game itself runs in, one of the five the ROM holds (English, French, German, Spanish, Italian). It changes the game's memory, so every copy of that player's console (the Shadow's, the other PCs' on a Visit) runs in it too.
_Avoid_: locale, region

**Language file**:
A translation a player loads (docs/language-files.md): the game runs in English and the file's text is drawn over it on that player's screen only. Players share the files; the site never stores them.
_Avoid_: language pack, mod, patch
