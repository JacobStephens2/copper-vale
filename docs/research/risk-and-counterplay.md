# What makes a gamble worth taking?

Suppose your two most likely moves in Copper Vale are to upgrade your own mill or to cut my Alder–Pine line. Wiring Elm pays me six against either move. Boosting High Mill instead offers eight if my line holds and zero if you cut it. The arithmetic is public. The interesting unknown is whether you have a better use for this turn.

For these two replies in this round alone, if I think the probability of the cut is p, the boost pays 8 × (1 − p) in expectation. That beats six when p is below one quarter. In a real match I also care about tomorrow’s loop, the permanent upgrade and what you forgo by cutting. And you could cut a different link, which [changes where I should build](copper-vale-playtest.md#start-with-one-exposed-line).

## Three different questions about luck

George Skaff Elias, Richard Garfield and K. Robert Gutschera use luck, skill and the return on effort to compare very different games in [*Characteristics of Games* (MIT Press, 2012)](https://www.penguinrandomhouse.com/books/655769/characteristics-of-games-by-george-skaff-elias-richard-garfield-and-k-robert-gutschera-foreword-by-eric-zimmerman-and-peter-whitley/). The specific arguments below come from Garfield's own essay and interview.

1. **How much can I learn, and how often will learning pay off?** In [Luck and Games](https://magic.wizards.com/en/news/feature/lost-shuffle-luck-and-games-2010-11-29), Garfield separates the skill a game involves from how consistently the better player wins. As a thought experiment, an arbitrary instant win could interrupt a deep game. The depth would remain, but a win would tell you less. For this project, measure both whether a player can improve a decision and whether the improvement changes results over rematches.
2. **Where does the uncertainty come from?** Garfield's rock-paper-scissors example in [the same essay](https://magic.wizards.com/en/news/feature/lost-shuffle-luck-and-games-2010-11-29) makes unpredictability possible even when the rules never roll dice. David Sirlin's [Designing Yomi](https://www.sirlin.net/articles/designing-yomi) explains what to give a player before a simultaneous reveal. The rewards in this particular position and the opponent's incentives should suggest a read. A bot that secretly reads the player's submitted move would destroy this experiment.
3. **What is the random event asking me to do?** In [a 2012 interview](https://opinionatedgamers.com/2012/07/02/the-art-of-design-interviews-to-game-designers-20-richard-garfield/), Garfield describes dice that offer several uses and contrasts them with rolls that simply succeed or fail. Mark Rosewater [treats variation and player choice as separate dimensions](https://magic.wizards.com/en/news/making-magic/variance-part-1-2019-12-16). Here, input randomness means varying what I see before I commit. Output randomness means varying the result after I commit. A public draw can still feel arbitrary if it comes after several turns of irreversible investment.

## An experiment that can distinguish them

Only the first row is in the prototype. If the opening becomes routine, try the second row with the same opponent. Save the third for a separate experiment in voluntary risk.

| Version | Before committing | After committing | What would justify keeping it? |
| --- | --- | --- | --- |
| Read the rival | See the network, previous orders, charges and site values. | Reveal both orders. Apply the printed values. | I can explain what I thought my rival would do, even when I was wrong. |
| Vary the opportunity | Shuffle the values of mirrored town pairs before round one. Both players see the complete map. | Resolve as above. | The same opening stops working for a reason I can see before I act. |
| Offer a gamble | Show a safe mill payout of 4 and an optional equal-mean choice of 2 or 6 at even odds. | Only a player who accepted the gamble and powered the mill gets a draw. | I take the risk to change my chances of winning the match. The loss leaves me a decision. |

If I need five points to win and the rival has finished scoring, four guaranteed points are worthless to me. If I need three, four is perfect. The gamble has the same average in both positions. That difference is the case for letting players opt in. A roll that decides who won a carefully prepared contest would test a different idea.

A rival may randomize its orders. That makes its behavior uncertain even when every pair of orders always produces exactly the same result. For a clean comparison, fix the rival's choice before the player starts editing, and replay the same random sequence when repeating an opening.

## A triangle is a finding to look for

[Sirlin's balance essay](https://www.sirlin.net/articles/balancing-multiplayer-games-part-1-definitions) distinguishes having viable options from having reasons to choose between them that depend on an opponent. I would give each test player a habit, then ask where the habit fails.

- A player who **expands** can claim a mill while a rival upgrades, but can leave the supply line exposed.
- A player who **invests** in secure income can make a rival's cut worthless, but may concede a valuable site.
- A player who **disrupts** can interrupt several towns with one cut, but spends an order and a charge even when a new loop saves them.

These are hypotheses. A matrix of bot results can reveal a broken opening or a promising cycle. It cannot tell us whether a human saw the danger in time, whether a habit represents expert play, or whether the game is fun. A useful additional trial is to change only one public clue and see whether a person voluntarily changes a plan.

## Two compact precedents

In [Kingdomino, as described by the Spiel des Jahres jury](https://www.spiel-des-jahres.de/en/games/kingdomino/), taking a desirable tile can cost priority next round. A rival can see the price while there is still time to act on it. In [Reiner Knizia's High Society](https://store.asmodee.com/products/high-society), the player left with the least money is eliminated from consideration. This makes restraint depend on what others spent. In a duel that exact exclusion rule would risk turning the game into a contest to spend less, so test a temporary loss of options instead.
