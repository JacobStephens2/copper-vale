# Copper Vale

An untimed, 12-round duel between two electric companies. Reach a mill first, take the long way around to keep it connected, or cut the line your rival just bet the company on.

**[Open the playable prototype](copper-vale.prototype.html)** in a browser. The entire game is in one local file. It needs no server, installation or account. Closing the page clears the match.

For a quick introduction, choose **Try a position → Push your luck**. Boost High Mill and reveal. Use **Compare another order** to try connecting Elm against the same cut. The original score stands. **New match** lets you choose one of three bot rivals.

## Design notebook

- [Six ideas for a shared map](docs/design-space.md) and why the first experiment uses a network
- [How the strategy games we studied make rival plans readable](docs/research/strategy-precedents.md)
- [What hidden orders, a shuffled opening and an optional gamble would each test](docs/research/risk-and-counterplay.md)
- [Bot results and a short human playtest](docs/research/copper-vale-playtest.md)
- [Terms used in this project](GLOSSARY.md)

This is a disposable experiment on the local branch `prototype/copper-vale`. The open question is whether you can tell when to switch strategies, especially when the threat of a cut matters more than the cut itself.
