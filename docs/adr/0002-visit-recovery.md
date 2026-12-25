# Commit a Visit as one unit

Each Hero has a separate game instance because the game assumes a single player viewpoint and global state. A Visit advances those instances together on the server with in-process record exchange and saves the seats, guest home worlds and inputs in one SQLite transaction. Losing a connection removes its input source and preserves membership until an explicit departure.
