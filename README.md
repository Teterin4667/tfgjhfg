# VORTEX Trainer v0.3

C++ Script Hook V `.asi` starter for GTA V / Five Star Port 1.4.7.

## Menu controls

- F5 — open/close
- Up / Down — move through items
- Enter — activate selected item
- Escape — close

On Five Star Port 1.4.7, open the in-game **Mods** keys panel. The port displays
the keys used by the `.asi` script; while the menu is open it provides an on-screen
D-pad and Enter selection. This project does not implement a separate touch overlay.

## Included options

- Invincibility toggle
- Restore health and armour
- Repair current vehicle
- Clean current vehicle
- Clear wanted level
- Set clear weather
- Set midday

## Build

The workflow expects a compatible Script Hook V SDK at:
- `sdk/inc/script.h`
- `sdk/inc/natives.h`
- `sdk/lib/ScriptHookV.lib`

If those exact compatible files are not present, CMake intentionally stops with an
error instead of producing a misleading artifact. Push the repository to GitHub,
then run **Build VORTEX Trainer** in Actions.

## Compatibility warning

Five Star Port documents support for Windows `.asi` Script Hook V mods through its
built-in interpreter. It also documents that features which directly patch the PC
game's memory are disabled. This project is a source starter; it has not been
compiled or tested on the user's device, and a successful Windows build alone
does not guarantee every native call works in the iOS port.
