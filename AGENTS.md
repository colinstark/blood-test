This is a Blood workspace. `workspace.blood` makes every folder in `examples/` a member package.
Put `grants` in `workspace.blood` and keep the single `package.lock` at the root. Blood refuses `grants` in a member.
Run `blood guide` for syntax/laws, `blood guide std` for typed stdlib signatures, and `blood guide list` for all topics.
Run `blood check` and `blood test` after edits (both auto-sync disk).
