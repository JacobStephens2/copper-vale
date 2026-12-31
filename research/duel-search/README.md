# Searching for a deeper Line crews duel

Tools and results for finding Line crew rules with several good plans and real comebacks. The game reads rules as data (`lineRuleSets` in `copper-vale.prototype.html`), so a winner ships as one entry.

**Status:** unfinished. No rule set has passed. The remaining work is in GitHub issues.

## What is known

- 109,376 different rule sets were scored quickly. The best 3,000, then 300, were retested. The best 90 went into a hard round that retrains strong players for every test.
- The hard round stopped after 68 of its 90 minutes: 631 tests of 408 rule sets. `results/leaders.txt` ranks them.
- The leader averages 3.0 distinct plans (2.1 at its lowest) and 43% comebacks over 8 runs. The goal is at least 4, and about half.
- **One run proves nothing.** A rule set that first scored 3.9 plans and 50% comebacks averaged 2.2 plans over 9 runs. Rank by averages over at least 8 runs, with new seeds.
- **Classic isn't a one-plan game.** Its count of plans moved between 1.3 and 3.0 across 7 runs, and the second player family found no single best plan in it either. A memorised list beats the three built-in rivals, which shows they are weak. What Classic lacks is comebacks (10 to 16% in the first family, 5% in the second) and cuts that land (about 0.2 per company each match).
- In the first family, comebacks and landed cuts repeat well. The count of plans doesn't.

A comeback is a match won by the side behind at half time, out of matches with a half-time lead and a winner.

## Rule lines

`extend boost scout cut recover leg outage up scan cap stall post steal`, then pay for sites 0 to 14 (the other half mirrors it), then a bit mask of closed roads. Times are tenths of a second. `up` is pay added by a boost, `cap` the most charges, `post` is `guardPay`, `steal` is `capture`. Classic is `second-family/classic.txt`.

## Run it

`make`, and `make -C second-family`. Needs gcc, Python 3 and Node.

| Step | Command |
| --- | --- |
| Engine against the game | `node parity/variants.cjs`, `node parity/bot.cjs`, `node parity/classic.cjs`, `./slowcheck` |
| Quick search | `./search1 SEED SECONDS OUT` |
| Retest a list | `./refine IN OUT 4 8 8 24 10 2 PART PARTS` |
| Continue the hard round | `./climb2 IN OUT SECONDS SEED PART PARTS` (about 20 s per test, one core) |
| Rank | `python3 rank.py results/hard-round.txt NEW.txt` |
| Take the 20 leaders forward as `IN` | `python3 rank.py --top 20 results/hard-round.txt > IN` |
| Train the four rivals (`IN` holds one set) | `./batch2 IN OUT 3 15 SEED 0 1 v` prints one `plan` line per rival |
| Turn that output into game rules | `python3 mkrules.py OUT "Name"` |
| Second player family | `cd second-family && ./full.sh classic.txt 1 out.txt` (12.5 minutes, one core). The rules file holds one bare rule line. |

`IN` holds lines with ` R ` before the rule line. Lines from any stage work as input to the next.

## Folders

- `engine.c`: exact copy of the game's rules. `botA.c`: first player family, which matches `planDecide` in the game.
- `second-family/`: players written separately, with openings and look-ahead. Train them **only on frozen finalists**, and don't feed what they find back into the search.
- `playtest/`: the blind test page, its invitation and the script that reads answers. `python3 build.py old.json new.json` writes `out/`. `new.json` holds an early placeholder, not a winner.
- `page/`: the page for trying new rules beside Classic. `python3 build.py` writes `game.html`.
