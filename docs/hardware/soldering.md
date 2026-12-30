# Soldering guide: blade wires, breakouts, and the meter rituals

## What soldering actually is (30 seconds of theory)

You are not gluing. You are making a **metallurgical bond**: molten solder flows into the microscopic gap between a **pin** and the **plated hole** (its gold ring = the **pad**), wetting both, then freezes into one continuous conductor. Two things make or break it:

- **Heat both parts, not the solder.** You heat the pin *and* the pad with the iron, then touch the solder wire to the **heated junction** - it melts *from the parts' heat*, not from touching the iron. Solder melted by the iron alone and dripped on = a **cold joint** that looks connected but isn't.
- **Flux.** Metal oxidises the instant it's hot; oxide blocks wetting. The **rosin core** running through your 63/37 wire releases flux exactly when heated, cleaning the surfaces so solder flows. This is why you use rosin-core wire and never solid wire.

---

## Bench setup (do this before the iron is hot)

- **Ventilation:** open a window or a small fan pulling air *sideways* across the bench (not at your face). Rosin smoke is an irritant, not acutely toxic, but don't breathe it. This solder is leaded - **wash hands before eating**, don't eat at the bench.
- **Surface:** something heatproof - a ceramic tile, a metal tray, the back of a baking sheet. Not the nice table.
- **Light + magnification:** bright, raking (from the side - it makes joint shape readable). Your phone camera in macro is your inspection microscope.
- **Third hand:** a blob of Blu-Tack or a bit of masking tape holds a board steady. You have two hands: one iron, one solder wire - the board must not be the third.
- **Tip choice: a 2 mm bevel ("hoof")** - its small flat face is what bridges pad+pin in the joint section. Not a needle tip: a point contact transfers almost no heat, and joints go slow and cold.
- **Tip tinning (first power-on ritual):** iron to temperature → wipe once on the brass wool → melt a little solder onto the tip until it's silver and shiny → wipe again. A shiny tinned tip transfers heat; a dull grey/black tip doesn't. Re-tin like this every ~10 joints and at every "why won't this melt" moment.
- **Temperature:** **300-320 °C.** (183°C melt + ~120-140°C working margin.) If joints are slow, re-tin the tip *before* you reach for the temp dial - a de-tinned tip is the usual culprit, not low heat.

---

## Joint - the motion you'll repeat 200 times

![The joint: anatomy, the 4 steps, good-vs-bad gallery](diagrams/soldering.png)

The rhythm, four beats, ~3 seconds total:

1. **TOUCH** - lay the iron tip so it contacts **both the pad and the pin at once** (tip angled ~45°, the flat of the tip bridging them). Count "one-mississippi" - you're heating both parts.
2. **FEED** - touch the solder wire to the **junction on the far side from the iron** (so it has to melt off the *parts*, proving they're hot enough). Feed a ~2 mm nibble. It should flow and cup around the pin in ~1-2 s.
3. **WIRE OUT** - pull the solder wire away *first*, iron still down.
4. **IRON OUT** - lift the iron straight up. **Don't touch, blow on, or move the board for ~2 seconds** while it freezes. Eutectic sets fast; just don't disturb it.

**A good joint = a tiny shiny concave "volcano"** - solder fillets up from the pad to the pin, the pin's outline still visible through it, surface bright. Not a ball, not a dome, not dull.

### Reading joints (inspect every board before the next)

| Looks like | It is | Fix |
|---|---|---|
| Shiny concave volcano, pin visible | **Good** | move on |
| Ball sitting *on* the pin, not touching the pad | Solder wet the pin only (pad wasn't hot) | reheat with the tip pressed on the **pad**, add a touch of solder |
| Dull, grey, grainy, lumpy | **Cold joint** (moved too soon / too little heat) | just reheat it 2-3 s until it flashes shiny, lift, hold still |
| Solder blob linking two adjacent pins | **Bridge** (too much solder) | drag the clean hot tip across the gap to pull it apart; or lay desoldering braid on it + iron to wick the excess away |
| Brown crusty residue around joints | Flux residue (harmless, cosmetic) | leave it, or wipe with isopropyl once cool |

**When in doubt, reheat.** Eutectic solder tolerates reflowing many times. A joint you're unsure about costs 3 seconds to redo and zero to inspect.

---

## Blade wires - four tails, no headers

![Full T-ETH-Lite S3 pin map (vendor card redrawn): silkscreen, GPIO, peripherals, build roles, which side](diagrams/headers.png)

Do not fit the pin-header strips on a blade, and do not run Dupont jumpers from the breakout to the blade. Each blade gets four short 22 AWG tails, soldered into the holes. The strips LILYGO ships stay in the bag. The vigía's DevKitC is the board that still takes headers; that work is the last section.

The map is how you find the four holes. You are not installing the strips drawn on it.

### Which face is which
**The RJ45 side is the face where the Ethernet jack's opening, the two buttons (RST + BOOT), and the metal ESP32 can live.** The silk you read is on that face. The joints are made on the **other face - the W5500 side**.

**WARNING: this board has NO "flat back" - both faces carry components and full pin silkscreen** (the W5500 chip, the TF-card slot and the POWER/LINK/ACT LEDs live on the solder side). Never identify the sides by "components vs bare" or by where labels are printed - identify by **RJ45 opening + buttons + ESP can = silk side; W5500 + TF slot = solder side**.

On the solder side, keep the iron's barrel clear of the **TF-card slot** at the can end (its shell tabs are factory-soldered and grounded - extra solder on a tab is harmless if isolated, but a melted shell is avoidable). A header strip standing on 31 pins would stop the blade lying flat in the bohío. That is another reason the strips stay off.

### Real pin map (vendor pinout, LILYGO T-ETH-Lite ESP32-S3)
Every wire this build ever attaches lands on **one row - the SERVICE ROW** (the edge whose corner pin reads `5V-IN`, up at the ESP-can end). The other row is the **expansion row**: all free IO, untouched by the core build. Wire by the silkscreen on your board; the map:

| service row (can end → jack end) | GPIO | in this build |
|---|---|---|
| `5V-IN` | - | **POWER IN**: breakout's red wire. Net `VBUS` → ideal-diode Q1 → internal `VCC5V` rail |
| `GND` | - | **POWER IN**: breakout's black wire |
| `TXD` | 43 | free (UART0 console pins - unused in this build) |
| `RXD` | 44 | free (UART0 console pins - unused in this build) |
| `RST` | - | the RST button does this - never wired |
| `00` | 0 | strapping + the BOOT button - never wired |
| `01` `02` `41` `40` `39` `38` `21` | same | free |
| `46` | 46 | **strapping - never wire** |
| `GND` | - | spare ground |
| `5V` | - | = `VCC5V`, the post-protection internal rail (schematic-confirmed - hence silent to `5V-IN`) - never feed power here, do-not-wire |

Expansion row (can end → jack end): `3V3 · 04 · 05* · 06* · 07* · 15 · 16 · 17 · 18 · 08 · 19 · 20 · 03 · GND · 3V3` - all free IO except **`03` = strapping, never wire**. `*` = doubles as the TF-card SPI, relevant only if a card is ever inserted. GPIO **09-14 are consumed by the W5500 on-board** and appear on no header. The strapping rule as it lands on this board: `00`, `03`, `46`, and `45` stay bare. `45` lives on the separate 3-hole header (P4: `47`/`48`/`45`, near the PoE footprint). Schematic bonus: expansion-row `19`/`20` are **USB_N/USB_P, the S3's native USB-Serial-JTAG**. The four tails land there, plus `5V-IN` and `GND`, and a blade flashes over `/dev/cu.usbmodem*`. Chain detail is in `power_circuits.md`. Full schematic: the T-ETH-Lite-S3 PDF in LILYGO's `LilyGO-T-ETH-Series` GitHub repo.

| wire | breakout hole | blade hole |
|---|---|---|
| red | `VBUS` | `5V-IN` |
| black | `GND` | `GND` |
| white | `D-` | `19` (USB_N) |
| green | `D+` | `20` (USB_P) |

On an upright breakout the `D+` and `D-` silk is swapped relative to the flat boards. Follow the printed labels, not the position you remember from the last board. CC and SBU stay empty.

### The four joints
Same touch-feed-out rhythm as any other joint. Strip a few millimetres, tin the tail, then heat the pad and the wire together and feed solder to the junction. One wire, one hole. Inspect under raking light before the next tail. The holes sit 2.54 mm apart, so keep each feed to a ~2 mm nibble. A bridge is a 5-second fix (drag or wick), and it has to be caught before power.

### Meter check per finished blade (before it EVER sees power)

**Setup (once):** black → COM, red → V/Ω, mode = continuity •))) via FUNC/SEL (never AUTO - no beep, range-hunts). Tips together = beep. Probe the soldered tails, not the empty holes beside them. The vigía's DevKitC has its own ritual in the last section.

| Touch | Pass |
|---|---|
| breakout `VBUS` ↔ blade `5V-IN` | beep |
| breakout `GND` ↔ blade `GND` | beep |
| breakout `D-` ↔ blade `19` | beep |
| breakout `D+` ↔ blade `20` | beep |
| blade `5V-IN` ↔ `GND` | silence (a solid beep is a short: stop) |
| `D+` ↔ `D-`, and each of them ↔ `VBUS` and ↔ `GND` | silence |

**Notes:**
- `5V-IN` is net **VBUS**, alone behind ideal-diode Q1. The pin marked `5V` is `VCC5V`, after that diode. Never feed power there.
- **RJ45 shell exempt.** Ethernet shields are cap-coupled. Never probe the jack's gold fingers.
- **At first power-up, DC-volts mode:** `5V`↔`GND` ≈ **4.9-5.25 V, 5.2 typical**, then `3V3`↔`GND` ≈ 3.3 V. The red LED says the same thing with less precision. One blade at a time.

---

## Breakout wires - 4 blades, 4 wires each = 16 joints

![Per-pin breakout map: every breakout carries the full 4-pin harness](diagrams/breakout.png)

Four Adafruit boards - one per blade - across three SHAPES (forget product numbers): **FLAT** (port lies along the edge), **UPRIGHT/VERTICAL** (port points up - this shape's D+/D- hole order is REVERSED), **RECESSED-PORT** (port sunk into a cutout, made for flush panel mounting). All of them are "downstream" boards = the 5.1 kΩ CC resistors that tell a USB-C source a sink is attached are already on the PCB - which is exactly why the CC/SBU holes never get wired. The fuse-board sockets are dumb: plus and minus only (`power_circuits.md`).

**Every breakout gets the same four wires: `GND`, `VBUS`, `D-`, `D+`.** The full harness is what lets any blade be flashed over its own cable - `power_circuits.md`'s two-islands section carries the reason.

### Hole map (FLAT board shown; all shapes carry the same four nets)
The 8 holes in silkscreen order (the labels **zigzag between two printed lines** - each label still belongs to one hole; order verified from Adafruit's own PCB design file):

| hole | wire? | soldered to |
|---|---|---|
| `GND` | black wire | blade `GND` |
| `VBUS` | red wire | blade `5V-IN` |
| `SBU2` | ✕ empty | never |
| `CC1` | ✕ empty | never (its 5.1k resistor lives on the board) |
| `D-` | white wire | blade `19` (USB_N, expansion row) |
| `D+` | green wire | blade `20` (USB_P, expansion row) |
| `SBU1` | ✕ empty | never |
| `CC2` | ✕ empty | never |

The four wanted holes form **two adjacent pairs** (`GND`+`VBUS` and `D-`+`D+`). Solder the wires into those holes. Do not fit the breakout's pin strip. **Why the data wires matter:** plugged into the PC, the breakout powers AND USB-connects its blade (hold BOOT, tap RST → `/dev/cu.usbmodem*` → esptool) - the whole flash path with no UART bridge. The four tails stay soldered.

### Shape notes
- **UPRIGHT-PORT:** TWO identical 8-hole rows on opposite edges - pick either. **Its D+/D- hole order is REVERSED vs the flat and recessed boards** - wire by the silkscreen label, never by position copied from another board.
- **RECESSED-PORT:** same row layout as the flat board.

### Method
Feed each wire in from the label side and solder it on the bare underside. Same joint as the blade holes, on bigger and lonelier pads. A scrap of tape holds these tiny boards still.

### Breakout meter checklist (per board)
**COLD - continuity •))):**
1. `VBUS`↔`GND` → silent
2. `D+`↔`D-` silent; each of `D+`/`D-` ↔ each of `VBUS`/`GND` silent (4 touches)

**BOND - Ω mode:**
3. `GND` pin ↔ tip pressed into the empty `CC1` hole → **≈ 5.1 kΩ** - one reading proves the GND joint bonds AND the ask-for-5V resistor is real (`CC2` hole = second opinion). The resistors are the tiny parts marked **512** on the board (= 51 + 2 zeros = 5100 Ω). Continuity mode stays SILENT on this path by design (5.1 k is far above the beep threshold) - the number is the pass signal. OL = press the tip harder into the hole's plating before suspecting the joint. *(nets verified from Adafruit's .brd files)*
4. upright-port only: `GND` pin ↔ connector shell → beep (shell grounded on this variant only - don't chase shells on the other two, they're not in the GND net)

**LIVE - DC volts = the V⎓ symbol, V over line+dashes (breakout ALONE, nothing wired downstream). Volts mode LISTENS to live circuits; Ω/beeper modes stay for dead ones:**
5. fuse-board C-to-C in → `VBUS` pin ↔ `GND` pin → **≈ 4.9-5.2 V**
6. unplug, **flip the C plug**, re-plug → same reading (each orientation uses a different CC resistor - the flip tests both)
7. unplug. Board proven end-to-end. (`D+`/`D-`: no cold test exists - the proof is the blade enumerating as `/dev/cu.usbmodem*` on its first service plug.)

### Two lives of the same harness (all plug-in from here)
```
FEED    (steady, one per blade):  fuse board → C-to-C → breakout → red VBUS→5V-IN · black GND→GND · D+→20 · D-→19 → blade
SERVICE (flash/console):          PC → a laptop C-to-C, rail lead removed → the same breakout → the same four tails
```
One 5 V source per blade at a time - **whoever holds the C-cable IS the power source**; GND always shared.

---

## Meter check - before any blade sees power

This is the one step that turns "I hope I wired it right" into "I know." With the multimeter in **continuity (beep) mode**, per blade, **before** first power-up:

1. Breakout **VBUS ↔ blade `5V-IN`** (through the soldered red tail) → **beeps** (connected).
2. Breakout **GND ↔ blade `GND`** (through the soldered black tail) → **beeps**.
3. Blade **`5V-IN` ↔ `GND`** → **silence** (NO beep). *A beep here = a short; find and fix it before power, or you damage the board.*

Passed all three? Plug in that blade’s C-to-C from the fuse board. The blade's onboard power LED lights; nothing gets more than mildly warm. Wait, watch for 20 s, then move to the next blade. **One board at a time** - if something's wrong you want it isolated to one board, not smoking across four.

---

## Safety recap (the short list that matters)

- **Never dual-power:** a blade must never see two 5 V sources: its cable is in the fuse board OR the PC. Two 5 V sources fighting = damage.
- **Hot iron discipline:** it looks identical hot and cold. Return it to the stand every single time you let go. 320 °C brands skin instantly.
- **Leaded solder:** wash hands before eating; don't eat/drink at the bench; ventilate.
- **ESD:** touch a radiator before handling boards; hold by edges; don't build on carpet in socks.
- **Strapping pins:** GPIO **0, 3, 45, 46** stay bare. The four tails land only on `5V-IN`, `GND`, `19`, and `20`.

---

## First-timer troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| Solder won't melt / balls up on the tip | De-tinned (dull) tip, or not heating the parts | Re-tin: wipe brass wool, melt fresh solder on tip. Then heat the *junction*, not the wire |
| Joint looks dull/grainy | Moved before it froze, or too cool | Reheat 2-3 s until it flashes shiny, hold dead still 2 s |
| Two pins bridged | Too much solder | Drag clean hot tip across the gap; or wick with braid |
| Pad lifted / ring came off | Too much heat too long (>~10 s on one spot) | Rare on plated holes; if it happens, the pin still works via the other side's pad - or move to a spare board |
| Tail crooked in the hole | Moved before the joint froze | Reheat that one joint, hold the wire still, lift the iron |
| Whole thing intimidating | First time | Finish one blade, meter it, and power it alone before starting the next |

---

## Display node headers - the DevKitC

![Display DevKitC headers: which side, the work, meter ritual, signal map](diagrams/display.png)

- **Which side:** component side = the S3 module + TWO USB-C ports + RST/BOOT buttons → long pins UP there, solder on the back. Unlike the T-ETH-Lite, **this board genuinely has a flat back** - though labels are printed on both faces, which is handy mid-solder.
- **Method:** the two supplied strips (~22 pins each - count yours), tack-and-square, ~44 joints.
- **Meter mini-ritual after:** rails silent (`3V3`↔`G`, `5V`↔`G`, `5V`↔`3V3`); neighbour walk both rows **with the DevKitC amendment: neighbours sharing a printed name legitimately BEEP** (this layout has `3V3`|`3V3` side by side; same for any adjacent `G`|`G`) - **every differently-named pair must be silent**, and if `5V` sits next to a `G`, that pair gets an extra beat (a bridge there = power short); positives: the multiple `G` pins interbeep; USB-C shell↔`G` likely beeps (typical grounded shell - silent = don't chase). Silkscreen names differ from the blades (`G`, not `GND`) - wire by what your board prints.
- **The hookup is ZERO-solder:** the TFT's **Interface 2** is a labelled 13-pin header, and the included loom (white JST plug → 13 female Duponts) is the entire connection - JST into the display, females onto these soldered pins. The white ribbon belongs to **Interface 1** (alternative FPC path) - unused. An onboard level-shifter chip is present; `VCC`→**3V3** stays the choice regardless.
- **Interface-2 map, transcribed from the unit's silkscreen** (record it in your hardware inventory too):

| Loom wire | TFT pin | → DevKitC | Loom wire | TFT pin | → DevKitC |
|---|---|---|---|---|---|
| RED | `VCC` | **3V3 (never 5V)** | PURPLE | `LCD_RST` | IO8 |
| BLACK | `GND` | `G` | BROWN | `LCD_BL` | IO7 (backlight) |
| BLUE | `MISO` | **leave UNWIRED** | GREY | `TP_SDA` | IO1 (touch I2C data) |
| YELLOW | `MOSI` | IO11 | DARK-BLUE | `TP_SCL` | IO2 (touch I2C clock) |
| ORANGE | `SCLK` | IO12 | DIRTY-YELLOW | `TP_INT` | **IO42** (beside SCL) |
| GREEN | `LCD_CS` | IO10 | DIRTY-PURPLE | `TP_RST` | **IO41** (beside IO42) |
| WHITE | `LCD_DC` | IO9 | | | |

  *(Wire colours = the physical loom's Dupont colours.)*

  Plus, elsewhere on the node: LED data→IO4 (via the shifter board).

