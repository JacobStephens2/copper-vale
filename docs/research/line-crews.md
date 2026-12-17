# When is a guard worth more than another town?

The [3D prototype](../../copper-vale.prototype.html) keeps the original graph. It gives each company two crews and a public road network. A crew committed to a job cannot defend its old site. A rival can see the departure before it knows the destination.

## What we took from Sirlin

In [*Playing to Win*, “Spies of the Mind”](https://www.sirlin.net/ptw-book/7-spies-of-the-mind), David Sirlin asks how much a game rewards correctly reading the opponent. In the [*Codex* rulebook’s Patrol Zone section, printed page 5](https://teseraru.com/images/items/837523/codex_rulebook_46.pdf#page=7), committing a ready unit to defense precludes other uses of that unit. Its position tells the attacker what it will protect.

In Copper Vale you can spot a departing crew in local sight. A scout can identify its order early. If you see East leave Low Mill, a cut might pay off. If East sends a second crew to Birch before the cut lands, you lose your charge and East gives up time elsewhere. A loop frees the crew for another job, but building the loop takes time too.

## A controlled exchange

With Alder and High Mill lit, West earns six points per second. Test a cut on the line between them. From the same starting network, these responses produced different results in the simulation at `70a36fc`.

| West’s decision | Outcome when East’s cut resolves |
| --- | --- |
| Leave Crew 1 at High Mill | Crew 1 blocks it, then recovers for five seconds. Income stays at six. |
| Send Crew 1 to scout | The mill goes dark. Income drops to two for up to 14 seconds, a potential loss of 56 points. |
| Send Crew 1 away and bring Crew 2 from Pine to Alder in time | Crew 2 blocks it. Income stays at six. Both crews are committed. |
| Build Ivy before the cut | The line breaks. The mill stays lit through Ivy and income stays at eight, including Ivy’s two. |

This establishes that position changes the outcome. The next question is whether a person can spot the opportunity in time and whether they sometimes prefer to accept the outage.

## How the opening played

In an early run Breaker lost all 36 scripted games. It sent a crew across the valley to scout before funding its own expansion. It also spent charges on lines with visible detours. The revised bot discounts early scouting, checks for visible paths around each cut and considers how much income is exposed. It can still misread routes behind the fog.

The next run used 40 seeds per matchup, 0 through 39. West reconsidered once per second after each crew became available. Every script valued paying sites and boosts and discounted travel. Each row changes the priority of one kind of order. The table counts West wins out of 40, across 600 simulated games.

| West’s priorities | Prospector | Engineer | Breaker |
| --- | ---: | ---: | ---: |
| Expand and boost | 19 | 25 | 30 |
| Give extra weight to loops | 8 | 6 | 26 |
| Prioritize unguarded cuts and scout Ash | 7 | 9 | 7 |
| Weigh cuts by estimated exposed income | 12 | 20 | 11 |
| Start weighing those cuts after 39 seconds | 16 | 24 | 28 |

Growth won most often in each column. Early disruption cost the attacker considerable travel and future income. In a second batch on seeds 40 through 79, a script that valued cuts more as the clock ran down, favored loops after 30 seconds and responded to visible cuts won 16, 27 and 21 games respectively. Growth won 18, 27 and 24. Each company’s site contributions summed to its final score throughout.

These are scripted openings and responses. None establishes a balanced cycle of counters. A useful human playtest would offer the same exposed mill twice, once with East’s nearest crew guarding and once with it traveling away. Ask which job the player chooses for Crew 2, and what they expect that decision to cost.
