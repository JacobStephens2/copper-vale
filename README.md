# Copper Vale

The flood washed out Copper Vale’s lines. The towns can afford one crew to rebuild before winter. In a six-minute trial on an isolated grid, you run West’s clockwork machines against East for the contract.

**[Open the playable prototype](copper-vale.prototype.html)** in a browser. The entire game is in one local file. It needs no server, installation or account. Closing the page clears the match.

Choose **Learn with Nell** to select a worker, haul copper, place a workshop, train a Warden and take your first beacon. Nell pauses for decisions and runs the work at double speed. **Return to game** restores the match you left.

## Field trial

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

Under **New match**, select **Simultaneous rounds · Open map** for the original untimed duel. Choose **Try a position → Push your luck**. Boost High Mill and reveal. Use **Compare another order** to try connecting Elm against the same cut. The original score stands. Both modes offer three bot rivals.

## Design notebook

- [Six ideas for a shared map](docs/design-space.md) and why the first experiment uses a network
- [How the strategy games we studied make rival plans readable](docs/research/strategy-precedents.md)
- [What hidden orders, a shuffled opening and an optional gamble would each test](docs/research/risk-and-counterplay.md)
- [Bot results and a suggested playtest for simultaneous rounds](docs/research/copper-vale-playtest.md)
- [Terms used in this project](GLOSSARY.md)

This is a disposable experiment on the local branch `prototype/copper-vale`. The open question is whether you can tell when to switch strategies, especially when the threat of a cut matters more than the cut itself.
