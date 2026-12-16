# Copper Vale

Race a rival electric company for 100 seconds. Reach a mill first, build a second path to keep it lit, or scout the fog and cut the line your rival depends on.

**[Open the playable prototype](copper-vale.prototype.html)** in a browser. The entire game is in one local file. It needs no server, installation or account. Closing the page clears the match.

Choose **Learn with Nell** for five short lessons on the live map. Nell pauses for decisions and runs the work at double speed. **Return to my game** restores the match you left.

## Real time with fog of war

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
