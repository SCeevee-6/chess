# Seven-move chess survival experiment

From the standard starting position, each player separately has a strategy to avoid being checkmated through the opponent's seventh turn. This is a bounded computation. It gives no game-theoretic value for the full game. No novelty claim.

## Replay

Use Linux, GCC with C++20, about 1 GiB RAM per run, Python 3.12 and the chess package (tested with 2.0.0). Run `python3 -m pip install chess==2.0.0` and `bash run.sh`. The two log names identify the attacker. To use a shorter horizon, run `./survival 0 5` for five White attacks or `./survival 1 5` for five Black attacks.

## Argument

At an attacker node with d remaining attacks, every legal move must lead to successful defense with d-1 attacks remaining. No legal attack means the game has ended safely for the defender. At a defender node one legal successful reply suffices. With zero attacks remaining any legal reply establishes survival. With no legal defense, survival holds exactly when the defender is outside check. This proves the recursion by induction on remaining plies. Ignoring draws by repetition or dead position can only create extra attacks. Neither the clock nor a draw claim is needed.

On the last attack only checks can mate. A direct slider check must land on a line through the king. A discovered check must vacate such a line, except when en passant removes a second piece or castling moves the rook. All en passant candidates, promotions and castles are retained. The resulting candidates are tested for actual check and legality.

The table stores only successful attacker nodes. The attacking color is fixed per run. Board equality includes both colors, piece types, castling rights and the en passant square. Hash collisions can evict entries. They cannot authorize a different board. Longer survival implies shorter survival. Counts include failed trials and repeated expansions after eviction.

The first priority after captures is the king knight to f3 or f6. No capture is available on either player's first turn. The Black-attacker log has one expansion at depth seven and zero failures there, so 1.Nf3 succeeded. The White-attacker log has 20 expansions at depth six and no failures or hits there, so 1...Nf6 succeeded against each opener. Later replies depend on the position.

## Checks and limits

The initial legal path counts at depths 1 through 5 were 20, 400, 8902, 197281 and 4865609. The negative control detects Fool's mate. The Python comparison tests both legal moves and the filtered check generator on seeded random games, favoring special moves. This checks move generation only. The logs require rerunning the solver for verification. No independent proof checker or complete strategy tree is included.

The next experiment should record the chosen defensive moves and verify them with a separate move generator. Extending the depth alone still leaves exponential growth.
