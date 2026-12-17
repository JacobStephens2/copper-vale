# Copper Vale

The flood washed out Copper Vale’s lines. The towns can hire one company to rebuild before winter. West and East compete on a test grid where each side can trigger outages to see how well the other holds up.

**[Play Copper Vale online](https://games.stephens.page/copper-vale/)** or open the [offline prototype](copper-vale.prototype.html) in a browser. The local file needs no server, installation or account.

The [games catalog](https://github.com/JacobStephens2/games/tree/main/src/copper-vale) hosts a separate copy with seeded replays. Its optional [Long Blackout challenge](https://games.stephens.page/copper-vale/?seed=remix:winter) extends cuts from 14 to 20 seconds in Line Crews. Changes to this prototype do not automatically update the catalog.

Refresh in the same tab to pick up where you left off. Real-time games return paused. Each tab keeps its own match in browser session storage, so closing the tab can clear it. **New match** replaces the current game.

## Line crews · 3D network

**Learn with Nell** walks you through a duel in five moves. Try sending Crew 1 to High Mill while Crew 2 scouts Ash. When you see East’s crew move, decide whether to leave Crew 1 guarding the mill or send it to earn more elsewhere.

You have **100 seconds**. Every second, each site with an unbroken path to your generator earns its displayed value. The higher accumulated score wins. Equal scores draw. **Scores & log** shows your income by site and both totals at 25-second intervals. East’s individual sites appear in the report after the match. The final chart shows both sides’ payouts each second. Hover, tap, or focus the chart and use the arrow keys to compare rates.

**Press 1 for Crew 1 or 2 for Crew 2.** Q and W select the same crews. The original A and B shortcuts still work. You can click a marker or a crew card instead. The selected marker turns gold and stays selected across orders. Select the same crew again or choose **Auto** to send the nearest free crew. Nell chooses the crew during lessons.

Hover over a job to preview its route, travel time and consequences. Click to give the order. Your first order starts play. Travel takes 1.8 seconds per road, even across a broken line. A crew must finish its job before moving again. You can queue one follow-up between the two crews. Esc clears it and returns to Auto.

When a truck parks, look for the worker in a yellow hard hat. The countdown above the truck and the ring around the site track the work remaining after arrival. When the job ends, the worker returns to the truck. A shield on a friendly site means the crew is guarding it.

| Job | Time after arrival | What changes |
| --- | ---: | --- |
| ＋ Build | 5.2s | Claim a neighboring site and connect every adjacent friendly site. Simultaneous finishes close the site. |
| ↑ Boost | 4.4s | Add two points per second and refill your cut charge. Each paying site allows one boost. |
| ? Scout | 2s | Drive to a hidden site or a rival town or relay. Reveal nearby sites and orders for 22 seconds. East keeps ownership. To interrupt power, cut a line. |
| ✂ Cut | 4.4s | Spend your charge on a visible rival line bordering your grid. It goes down for 14 seconds unless guarded. A loop can keep power flowing. |
| Guard site | On arrival | An idle crew at a friendly site blocks the first cut on any line touching it, then recovers for five seconds. Sending it away ends its guard. |

Space pauses both sides for planning. Scroll to zoom, then pan by dragging, using the arrow keys or moving the pointer to a map edge. Home or **Fit map** restores the full board. The 3D board uses a local copy of Three.js r187. If the browser cannot open WebGL 2, the game opens the earlier grid duel.

## Field trial

Choose **New match → Field trial · Units and buildings** for the six-minute game. Nell teaches you to select a worker, haul copper, place a workshop, train a Warden and take your first beacon.

Hold a bridge beacon uncontested for four seconds. Each beacon you own earns one point per second until East takes it. The first company to reach 360 wins. If both are short after six minutes, the higher total wins and equal totals draw. Disabling the rival headquarters wins immediately. **Scores** shows how many points each bridge contributed.

| To do this | Use these controls |
| --- | --- |
| Select units | Click one, drag a box around several, Shift-click to change the group, or double-click one type. |
| Give an order | Right-click the ground, copper, a damaged friendly building or a visible rival. You can also choose a command and click its target. Esc cancels targeting. |
| Build and train | Select a worker, choose a building and click visible ground. Select headquarters to train workers or a workshop to train Rovers and Wardens. Set a rally point to send recruits out. |
| Move the camera | Pan with the arrow keys, screen edges, middle drag or minimap. Scroll to zoom. C centers the selection. Right-click the minimap to send units. |
| Find your crew | H selects headquarters, I cycles idle workers, F selects your army. Ctrl plus a number from 1 to 5 saves a group. Press that number to recall it. |
| Plan | Space pauses both sides. Orders can be given while paused. Switching tabs pauses play. |

A worker carries 12 copper from a regular vein or 24 from a rich one. A depot shortens the return trip and adds five unit slots, up to 18. A watchtower protects a route. Building either ties up a worker and delays recruiting more machines. A Rover can get to a beacon first. A slower Warden can drive it off. Both companies see the terrain and public beacon ownership. Rival machines disappear outside local sight.

## Grid duel with fog of war

Choose **New match → Grid duel · Fog of war** for the 100-second network game. It has a separate five-lesson tutorial. The score adds up every second. The results show both totals at 25-second intervals.

Click a site to start working or choose **Start match** to use the order list. Each crew works independently. Pick another order while busy to queue it. **Pause** stops both crews and lets you plan. Changing tabs or opening a menu pauses the match, too. Music and effects start after interaction and have separate switches.

| Order | Crew time | What you gain |
| --- | ---: | --- |
| Extend | 6s | Claim a neighboring site and connect all adjacent friendly lines. The first crew to finish wins it. Simultaneous arrivals close the site. |
| Boost | 5s | Raise a lit town or mill's income by two per second and refill your charge. Each site can be boosted once. |
| Cut | 4s | Spend your charge to break one visible rival line next to your grid for 14 seconds. A loop can keep the far side lit. |
| Scout | 3s | Reveal a hidden site and its neighbors for 22 seconds. |

Each lit site reveals its neighbors. You can always see your own equipment and both scores. Teal and orange rings show visible work in progress. The bot has the same sight rules. At the end, the fog clears to show how each company built its grid.

## Replay the first experiment

Under **New match**, select **Simultaneous rounds · Open map** for the original untimed duel. Choose **Try a position → Push your luck**. Boost High Mill and reveal. Use **Compare another order** to try connecting Elm against the same cut. The original score stands. All four modes offer three bot rivals.

## Design notebook

- [Six ideas for a shared map](docs/design-space.md) and why the first experiment uses a network
- [How the strategy games we studied make rival plans readable](docs/research/strategy-precedents.md)
- [What two traveling crews change and how the bots played](docs/research/line-crews.md)
- [What hidden orders, a shuffled opening and an optional gamble would each test](docs/research/risk-and-counterplay.md)
- [Bot results and a suggested playtest for simultaneous rounds](docs/research/copper-vale-playtest.md)
- [Terms used in this project](GLOSSARY.md)

This is a disposable experiment on the local branch `prototype/copper-vale`. The open question is whether you can tell when to switch strategies, especially when the threat of a cut matters more than the cut itself.
