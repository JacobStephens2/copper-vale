# Copper Vale

**[Play in your browser](https://games.stephens.page/copper-vale/)** · [Play offline](#play-offline) · [Design notebook](#design-notebook)

Copper Vale is a **100-second real-time strategy duel**. You command West’s two line crews. A bot runs East.

A flood knocked out the valley’s power. The towns can hire one company to rebuild before winter, so they’ve set up a trial. Both companies can trigger outages on the test grid. Whoever delivers the most power wins the contract.

[![Crew 1 boosts High Mill while Crew 2 cuts the rival line between Ash and Birch. East is building toward Forge.](docs/images/copper-vale.png)](https://games.stephens.page/copper-vale/)

High Mill pays four points a second. Leave a crew there and it can block a cut. Send that crew to connect Ivy and the mill gets a second supply route. Can East get a truck there before you finish?

## Your first duel

Choose **Learn with Nell** for five guided orders, or try this opening yourself.

1. Press **1** and click **High Mill**. Your first order starts the clock.
2. Press **2** and click **Ash** across the river. Scouting reveals nearby sites and East’s orders for 22 seconds.
3. Once the survey finishes, look at **Birch**. If its supply line is exposed, click the scissors on the line from Ash. If a guard is waiting, you could send Crew 2 to connect Elm instead.

Every second, each site with a working path to your generator pays its displayed value. The highest **total** at the end wins. A cut stops future income while the site is dark. You keep the points you already earned. Equal scores draw.

After the duel, hover over the chart, tap it, or use the arrow keys to compare both income rates second by second. **Score breakdown** shows how much each site earned and both totals at 25-second intervals.

## Line crew controls

| Action | Control |
| --- | --- |
| Select a crew | Press **1** or **2**, click a truck marker, or choose a crew card. Q/W and A/B also work. The selected marker turns gold. |
| Send the nearest free crew | Choose **Auto** or select the same crew again. |
| Give an order | Hover over a site or line to preview travel time and consequences. Click to commit. |
| Queue a job | Give a busy crew its next order. The two crews share one queue slot. Esc clears it and returns to Auto. |
| Pause and plan | Press Space. Switching tabs also pauses the duel. |
| Explore the map | Scroll to zoom. Drag, move the pointer to an edge, or use the arrow keys to pan. Home or **Fit map** resets the view. |
| Adjust audio | The music and effects start after interaction. **Music** and **SFX** have separate switches. |

Each road takes 1.8 seconds to drive, even if its power line is down. A crew finishes its current job before leaving. The worker in a yellow hard hat and the countdown show when work has begun.

| Job | Time on site | What changes |
| --- | ---: | --- |
| ＋ Build | 5.2s | Claim a neighboring site and connect every adjacent friendly site. Simultaneous finishes close the site. |
| ↑ Boost | 4.4s | Add two points per second and refill your cut charge. Each paying site allows one boost. |
| ? Scout | 2s | Visit a hidden site or an East town or relay. See nearby sites and orders for 22 seconds. Ownership stays the same. |
| ✂ Cut | 4.4s | Spend a charge to interrupt a visible East line bordering your grid for 14 seconds. A loop can keep the lights on. |
| Guard site | On arrival | An idle crew on a friendly site blocks one cut on an adjacent line, then recovers for five seconds. Sending it away ends its guard. |

## Play offline

Download [`copper-vale.prototype.html`](copper-vale.prototype.html) using GitHub’s **Download raw file** button. Open the saved file in your browser. It includes the game, graphics, music and Three.js r187. No install, server or account is needed. Browsers without WebGL 2 open the earlier grid duel.

Refresh the same tab to resume a match. Real-time games reopen paused. Saves use browser session storage, so closing the tab can clear your progress. **New match** replaces the current game.

The [hosted edition](https://github.com/JacobStephens2/games/tree/main/src/copper-vale) adds seeded replays and the [Long Blackout challenge](https://games.stephens.page/copper-vale/?seed=remix:winter), where cuts last 20 seconds. That repository publishes the site separately.

## Other ways to play

**New match** offers four modes and three bot rivals. Start with **Line crews** for the 3D duel, try **Field trial** for unit control, or switch to **Simultaneous rounds** to take as long as you like over each move.

<details>
<summary>Field trial, grid duel and simultaneous rounds</summary>

### Field trial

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

### Grid duel with fog of war

Choose **New match → Grid duel · Fog of war** for the 100-second network game. It has a separate five-lesson tutorial. The score adds up every second. The results show both totals at 25-second intervals.

Click a site to start working or choose **Start match** to use the order list. Each crew works independently. Pick another order while busy to queue it. **Pause** stops both crews and lets you plan. Changing tabs or opening a menu pauses the match, too. Music and effects start after interaction and have separate switches.

| Order | Crew time | What you gain |
| --- | ---: | --- |
| Extend | 6s | Claim a neighboring site and connect all adjacent friendly lines. The first crew to finish wins it. Simultaneous arrivals close the site. |
| Boost | 5s | Raise a lit town or mill's income by two per second and refill your charge. Each site can be boosted once. |
| Cut | 4s | Spend your charge to break one visible rival line next to your grid for 14 seconds. A loop can keep the far side lit. |
| Scout | 3s | Reveal a hidden site and its neighbors for 22 seconds. |

Each lit site reveals its neighbors. You can always see your own equipment and both scores. Teal and orange rings show visible work in progress. The bot has the same sight rules. At the end, the fog clears to show how each company built its grid.

### Simultaneous rounds

Under **New match**, select **Simultaneous rounds · Open map** for the original untimed duel. Choose **Try a position → Push your luck**. Boost High Mill and reveal. Use **Compare another order** to try connecting Elm against the same cut. The original score stands. All four modes offer three bot rivals.

</details>

## Design notebook

When is it worth pulling a crew off a profitable site to disrupt your rival? In the early [line crew simulations](docs/research/line-crews.md), expanding and boosting beat the strategies that prioritized early cuts. The open question is whether a player who spots a rival leaving a line unguarded can do better.

- [Six ideas for a shared map](docs/design-space.md) and why the first experiment uses a network
- [How the strategy games we studied make rival plans readable](docs/research/strategy-precedents.md)
- [What hidden orders, a shuffled opening and an optional gamble would each test](docs/research/risk-and-counterplay.md)
- [Bot results and a suggested playtest for simultaneous rounds](docs/research/copper-vale-playtest.md)
- [Terms used in this project](GLOSSARY.md)

## License

Copper Vale is available under the [MIT License](LICENSE). See [third-party notices](THIRD_PARTY_NOTICES.md) for Three.js and the bundled development tools.
