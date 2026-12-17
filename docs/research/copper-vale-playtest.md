# Can position create a strategy triangle?

These results cover the original 12-round game. To reproduce the positions, choose **New match → Simultaneous rounds · Open map**. The real-time game has different timing, visibility and bot decisions. Its balance is still open.

**Provisional verdict.** Three different bots each won more often against one rival and lost more often against another. The smallest advantage was 113 games out of 2,000. That is enough to warrant playing this map by hand. A person may find a plan that beats all three.

[Play Copper Vale](https://games.stephens.page/copper-vale/) or open the [offline game](../../copper-vale.prototype.html) in a browser. The first script in the HTML file contains the rules and bot decisions for simultaneous rounds. Human playtesting is still open.

## Start with one exposed line

Play **Try a position → Push your luck**. High Mill and Alder have a single path home through Pine. Here is what the two choices earn West this round.

| Your order | East boosts its own mill | East cuts Alder–Pine | East cuts High Mill–Alder |
| --- | ---: | ---: | ---: |
| Boost High Mill | 8 | 0 | 2 |
| Connect Elm | 6 | 6 | 2 |
| Connect Ivy | 8 | 0 | 8 |

Choose **Compare another order** after the reveal or play **Close the loop** to see the same rival order from the same position. The upgrade survives the outage. Next round a new route can bring it back early. If the rival spends its charge cutting a line that you protected, it has given up its own upgrade and must boost to recharge.

**Beyond the loop** moves the cut one link uphill. Elm saves Alder but leaves High Mill exposed. Ivy protects the mill against that cut and adds two points of its own. A cut down at Pine would take out all three. This is why the location of a loop matters.

**Meet in the middle** tests two simultaneous claims. Both lose access to the site. **Turn the tables** lets you try the cut yourself. The ordinary match always uses the bot's own precommitted order.

## How the rivals fared

The same rules apply to both players. Available orders depend on position and charge. The three bots consider the current payout and the next two rounds of income, including when lines return. They weigh exposed income differently and have preferences for different orders. None receives a bonus against another style or reads the rival's pending choice. The last round weighs possible replies.

| First bot | Rival | First won | Drew | Rival won | First won as West / East |
| --- | --- | ---: | ---: | ---: | ---: |
| Prospector | Engineer | 1,136 | 72 | 792 | 558 / 578 |
| Engineer | Breaker | 1,025 | 63 | 912 | 497 / 528 |
| Breaker | Prospector | 1,030 | 96 | 874 | 509 / 521 |

Each row covers 2,000 matches, half with each bot as West. The direction of each advantage held on both sides. The three matchups suggest this interpretation, which needs a human check.

- **Prospector** favors taking new sites. An Engineer can lose the race to both mills by spending too long upgrading at home.
- **Engineer** values upgrades and dislikes exposing income. A Breaker has fewer good ways to spend a charge against a protected network.
- **Breaker** favors cuts that interrupt income. A Prospector can leave several valuable towns hanging from one line.

**A warning about averages.** Engineer won more often against Breaker but its aggregate margin was −2,262 points. Counting only the average score would reverse the verdict. Across all matchups, the player trailing after six rounds went on to win 1,925 of 5,507 games with a nonzero halftime lead. A comeback is possible. The figures leave open whether it felt earned.

## What changed during exploration

A first draft gave priority to one company on a contested site, alternating every round. In a small trial with two cautious bots the starting priority holder won 51 of 60 matches. The current rule closes a doubly claimed site. Watch for repeated collisions that make good openings feel empty.

A fixed stock of two cuts sometimes left little interaction after the opening. A one-charge limit with recharge on boost now makes upgrading a public warning. The first three bot preferences were tuned using exploratory runs, including many combinations that failed to show a cycle. The table uses a separate set of seeds after tuning. It establishes a property of these scripts on this one map. It cannot establish balance under stronger play, or prove which rule caused a matchup.

## A first human session

1. Play Breaker without the guided positions. Before the second reveal, say which connection looks dangerous and what the rival would give up by cutting it.
2. On one surprising turn, compare another order. Did the map show the danger soon enough? If the first sign was a drop in the total, improve the map before adding rules.
3. Play Prospector and try the same opening. Look for the first time you change your mind because the rival needs a site you can reach.
4. Try to win by always boosting, always rushing mills or always cutting the most expensive line. If a single habit wins repeatably against every style, revise the incentives. If the best response feels obvious every time, look for two threats competing for the same turn.

The strongest positive sign would be wanting an immediate rematch to test a different read. A close score by itself says little about that.

## Reproducing the table

From the repository root, run this local Node snippet. It reads the game's rules directly. Each seed pair plays both assignments of the rivals. Bot preferences vary by seed and round. The map, payouts and resolution rules stay fixed.

```sh
node <<'JS'
const fs = require('node:fs')
const html = fs.readFileSync('copper-vale.prototype.html', 'utf8')
const logic = html.split('<script>')[1].split('</script>')[0]
const { begin, plan, resolve, turns } = Function(
  logic + '; return {begin,plan,resolve,turns}',
)()
for (const [a, b] of [
  [0, 1],
  [1, 2],
  [2, 0],
]) {
  let wins = 0,
    draws = 0,
    losses = 0,
    lead = 0,
    flip = 0,
    margin = 0
  let west = [0, 0, 0],
    east = [0, 0, 0]
  for (let k = 5000; k < 6000; k++)
    for (let p = 0; p < 2; p++) {
      let s = begin(),
        half = 0
      while (s.t < turns) {
        const x = plan(s, 0, p ? b : a, k),
          y = plan(s, 1, p ? a : b, k + 10000)
        s = resolve(s, x, y).next
        if (s.t === 6) half = s.score[0] - s.score[1]
      }
      if (half) {
        lead++
        flip += half * (s.score[0] - s.score[1]) < 0
      }
      let diff = (s.score[0] - s.score[1]) * (p ? -1 : 1)
      wins += diff > 0
      draws += diff === 0
      losses += diff < 0
      margin += diff
      ;(p ? east : west)[1 - Math.sign(diff)]++
    }
  console.log({ a, b, wins, draws, losses, lead, flip, margin, west, east })
}
JS
```
