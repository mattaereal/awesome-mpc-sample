# Contributing to Awesome MPC Sample

Pull requests are welcome for new custom OSes, bootloaders, Knob FX plugins, developer tools, firmware compatibility updates, and Linux troubleshooting fixes.

## Checklist before opening a PR

- **Verify the link works.** Point directly to the official project repository or release page (avoid link shorteners or third-party re-uploads).
- **State tested firmware compatibility.** Every OS, bootloader, or mod must specify whether it has been tested on `1.3.0.12`, `1.4.0.8`, or both. If you are adding a custom OS, update both the compatibility table and the matching section in `README.md`.
- **State cost and license.** Make it clear whether a project is free, open-source, beta, or paid.
- **Keep entries concise and objective.** Use the format `- [Project Name](https://example.com) - Short factual description ending with a period.`
- **One resource per PR when possible.** Small, focused pull requests are faster to verify and merge.
- **No Akai firmware binaries or copyrighted factory content.** Link to Akai's official download pages or manifest only; never commit `.img` files or factory samples to this repository.

## Updating compatibility status

If a `1.3.0.12`-only OS adds verified `1.4.0.8` support (or a project goes unmaintained/archived), open a PR updating the table in `README.md` and link to the release tag or changelog that confirms the change.
