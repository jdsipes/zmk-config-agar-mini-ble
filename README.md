# zmk-config for Agar Mini BLE

Board: `klink` · Shield: `agar_mini_ble` (nRF52840, Adafruit UF2 bootloader)

## Secret macro (on-device, never in git)

A key-combo-triggered macro that types out a secret value (password, token,
etc.) without the value ever being stored in this repo. The secret is typed
in once, directly on the keyboard, and persisted to the nRF52840's
settings/NVS flash partition — a region separate from the firmware image, so
it survives normal `.uf2` reflashes (the same reason your BLE pairings
already survive firmware updates). A full chip erase would wipe it, same as
it would wipe BLE bonds.

Implementation: `config/boards/shields/klink_kbd/src/behavior_secret_{key,ctrl,play}.c`.

### Layout reference

**Entry/exit key**: the key that normally types `→` (bottom-right of the
letter rows, a layer-tap to layer 3) — hold it to reach layer 3. From layer
3, tapping `Tab` toggles record mode on. The same `Tab`-position key toggles
it back off once you're on the record layer.

**Layer 4 — the record layer** (positions shown using their normal-layer
labels as landmarks):

```
[CANCEL]  Q    W    E    R    T    Y    U    I    O    P   [COMMIT] [ - ]
[TOG 4]   A    S    D    F    G    H    J    K    L   [;]  [Enter]
[Shift]   Z    X    C    V    B    N    M    ,    .   [ - ]  [ - ]
        [ - ]  [Alt]     [hold: digits/symbols]  [Space]     [ - ]  [ - ]
```

- Letters, `;`, `Enter`, `Shift`, `Space` = silently captured, never sent to
  the host.
- Top-left (normally `~`/Esc) = **cancel** the current recording.
- Top-right (normally the GUI/`\` mod-tap, next to Backspace) = **commit**
  (save to flash).
- `Tab` position = **toggle layer 4 on/off** (same key both ways).
- Bottom-left thumb key (normally `Ctrl`) = **start** a new recording.
- The other left-hand thumb key (normally the `Space` that holds for layer
  2) = **hold for digits/symbols** (layer 5, below).
- Right-hand `Space` thumb key = types an actual space character into the
  secret.
- `[ - ]` = does nothing on this layer.

**Layer 5 — digits/symbols**, active only while holding the "digits/symbols"
thumb key from layer 4:

```
 Q W E R T Y U I O P  →  1 2 3 4 5 6 7 8 9 0
 A S D F G            →  -  = [ ] \ `        (and ; → ')
```

Everything else on layer 5 is transparent, so `Shift`, `Start`, `Space`, etc.
from layer 4 still work while holding it — e.g. hold `Shift` + hold the
digits layer + tap the `Q`-position key to record `!`.

### Recording a secret

1. **Enter record mode**: hold `→`, tap `Tab`. Release both — layer 4 stays
   active (it's a toggle, not a hold).
2. **Start**: tap the bottom-left thumb key (`Start`). Clears any old buffer
   and begins capturing.
3. **Type the secret**, character by character, on layer 4:
   - Lowercase letters: tap them normally.
   - Capitals: hold `Shift`, tap the letter, release `Shift`.
   - Space: tap the right-hand `Space` thumb key.
   - Digits/symbols: hold the left-hand digits thumb key, tap the
     corresponding letter-row key (e.g. hold it + tap `Q` for `1`). Combine
     with `Shift` for shifted symbols (e.g. `!`, `@`).
   - Nothing typed here is sent anywhere — no window shows it, no host
     receives it.
   - No backspace/edit. On a mistake, tap **Cancel** and go back to `Start`.
4. **Commit**: tap the top-right key — writes the captured sequence to flash
   and turns recording off.
5. **Exit**: tap `Tab` again to leave layer 4.

Example — recording `Hunter2!`: `Start` → hold Shift + tap `H`, release →
tap `u`, `n`, `t`, `e`, `r` → hold digits-thumb + tap `W` (=`2`), release →
hold digits-thumb + Shift together + tap `Q` (=`1`, shifted = `!`), release
→ `Commit` → `Tab` to exit.

### Playing it back

1. Click into wherever the secret should go (a password field, a text
   editor, etc.).
2. Hold `→` (reaches layer 3).
3. While holding it, tap the `;`-position key (`&secret_play`).
4. Release — the stored sequence types out automatically (~8ms between
   keystrokes).

### Notes

- If you toggle off layer 4 mid-recording without hitting **Commit** or
  **Cancel**, nothing is saved to flash, but recording state stays on
  internally — always end a session with Commit or Cancel, not just `Tab`
  away.
- On a board that's never had a secret committed, `&secret_play` safely
  does nothing.
- Test playback into a plain text editor first to confirm it's exactly
  right before relying on it in a real password field.
