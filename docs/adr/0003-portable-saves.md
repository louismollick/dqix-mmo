# Keep portable saves separate from exact recovery

A church save cannot restore an unfinished battle, menu or new Hero. Checkpoints include suspended calls and display state, so they require the same runtime and data version. A journal of applied inputs and committed frame numbers fills the gap between checkpoints, while the latest complete portable save and its predecessor remain separate.
