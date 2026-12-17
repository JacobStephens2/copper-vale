# Which risk belongs on the map?

**The first brief.** An untimed duel against one bot. Both players choose in secret, then deterministic rules settle the two orders. Reading the board should tell me when I can afford to grow and when I should spend a turn getting in your way. Position matters more than bidding.

**The grid duel.** In the second experiment, crews work independently in real time with fog of war. Is a three-second scouting trip worth delaying a six-second extension? Try scouting Ash after reaching High Mill. Then replay the opening and spend those seconds on a detour or an upgrade. Watch whether the information changes which line you cut or protect.

**The field trial.** Choose **New match → Field trial** to command individual machines on a larger map. Can a distant deposit pay for a second production line before East takes two bridges? Try spending the first 95 copper on a workshop at home. Then try sending a worker toward a rich vein with a Rover for protection. Compare points by bridge and see what was left undefended. The earlier bot matchup results only cover the simultaneous grid duel.

**The current duel.** [Line crews](research/line-crews.md) returns to the network. Two trucks travel between sites. Sending one on a job gives up its guard duty. Can I tell when it is safe to leave?

**A test for every pitch.** Freeze the board just before I commit. Move one opposing piece a single space. Can I give a reason to change a plan that looked good a moment ago? A second test is to let me stick with the risky move. It should sometimes work because you had something better to do than stop me.

## Six ways to make position matter

These are original sketches. Each uses a different reason for one player's move to change the value of the other's.

### 1. Copper Vale · network building · selected for play

Two towns are bringing electric light to a valley. I can reach High Mill now, or spend a round wiring Elm to protect the line through Alder. If you cut that line, the loop saves my income. If you claim the mill, I have spent the turn protecting a customer I never got.

[Play the prototype](../copper-vale.prototype.html) or [read the matchup results](research/copper-vale-playtest.md). The other five sketches remain alternatives.

**Plans to try.** Run a cheap trunk line, build a web, or shadow the other company and interrupt isolated branches. The web pays for safety in lost time. Shadowing should fail when there is no valuable weak point. Drop this version if harassing the nearest pole every turn beats building anything.

### 2. A republic of islands · shared districts

We place guild halls and public squares on separate islands. A bridge unites two districts and immediately pays the best represented guild in each trade. Either player can build the bridge. My long lead in glassmaking might pay you twice for weaving and books. I can train a weaver, race to bridge before your new workshop opens, or settle a third island to change the next merger.

**Distinctive risk.** I built most of this beautiful town and you might be the person who wants to connect it. Reject it if counting majorities takes longer than deciding when to build. The [monument example](research/strategy-precedents.md#what-makes-a-strong-investment-worth-contesting) is the useful precedent.

### 3. Switchback · maneuver

Mountain couriers score by reaching inns before a rival. Free couriers at home add to tomorrow's dispatch capacity. On the road, a courier may continue to the closest inn or occupy a pass and force a detour. Two visible forks share a shortcut that only one courier can use at a time. A long empty route can make a feint credible.

**Distinctive risk.** A fast courier leaving the hub costs future departures. Waiting at a pass costs a delivery even when the block succeeds. Reject it if one opening path can camp both forks.

### 4. The mill race · changing the land

A common headpond feeds a branching stream. Every pulse follows the visible slope. Both players secretly place a gate, deepen a channel or build a mill. A new upstream mill earns immediately but slows the water reaching the next wheel, including your own. A bypass built to starve my neighbor may start their lower mill.

**Distinctive risk.** The cheapest way to defeat a concentrated upstream economy can be to give it more water than it can use and collect its overflow. Reject it if players cannot trace a pulse with a finger before submitting.

### 5. Counterpoint · rhythm and territory

Two rival dance bands move through a procession. The public score shows when each square will fill with dancers. Play a long phrase to draw a crowd, break early to take a junction, or let a crowd pass and meet it again at the next refrain. Both bands can attract the same dancers, who keep walking.

**Distinctive risk.** A long phrase fixes your position in public. A rival can steal the next square while you finish the best passage. Reject it if a player can win by following the printed beats alone.

### 6. The last edition · information and logistics

Two printers lay post roads and choose when to publish. A scoop is worth more in towns that have yet to hear it. Roads carry both editions, so extending my network also helps you catch up. A press employee can go out to reserve a route, at the cost of delaying the next edition.

**Distinctive risk.** Publishing first reveals where demand is. Waiting lets you choose the route with better information, but the best readers may be gone. Reject it if being first pays everywhere regardless of topology.

## A useful idea we set aside

In a ferry auction the boats committed to a high-paying crossing can be unavailable next tide. In an early sketch, saving boats to expand privately made growth hard to punish. Making the shipyard contestable improved the interaction but the player was still comparing sealed numbers. The preference for a shared map rules that out as the first experiment. Keep the part where an opponent can see exactly which opportunity an investment has left open.

## What earlier work changes

- The earlier *Strategy Triangles* and *Watchfires* notes suggest looking for situations where a threat changes an opponent's plan even if it never lands. The existing Watchfires simulation already pits styles against one another on both sides of a map. The new question is whether a person can see **one** exposed place, price the danger and switch emphasis without racing a clock.
- The first Wire Report playtest recorded a missed objective change. Put the consequences on the affected locations and let the player inspect both orders before proceeding.
- In Clave's design log, a more expensive purchase became attractive when its benefit arrived predictably next turn. Give the player a way to see when an investment will first pay and how many chances the rival has to interfere.

Local references for the designer, relative to the project collection, are `games/src/watchfires/balance.test.ts`, `wire-report/docs/research/playtest-1-video-review.md` and `clave/docs/rules/decisions.md` (23 October 2026). Earlier sketches include *The Lodge*, *Gavel* and *Rivals* in the game-design notes. The game comparisons and the [analysis of risk](research/risk-and-counterplay.md) distinguish source material from design proposals.
