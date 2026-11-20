# CosmoLibre — on-device UX

How the clock behaves when you touch it. Anything that needs typing (Wi‑Fi
password, city, page layouts) happens in the web UI instead; the clock only
offers what works well with three touch pads.

**Inputs:** three touch pads on top (Left · Middle · Right). Each can be
*tapped* or *held* (about 0.8 s).
**Output:** 280×480 e‑paper panel and a small speaker.

## Principles

- **The face is the product.** The menu is for occasional changes.
- **Middle carries the important actions** (select, menu, stop). Left and Right
  are read through a shared analogue input and are less reliable, so they only
  move or page — never anything destructive.
- **Destructive actions** (Forget Wi‑Fi) live in the menu, behind a confirm
  screen.
- **Gentle on the panel:** moving the cursor uses partial refreshes; entering or
  leaving the menu, and once an hour, does a full refresh to clear ghosting.
- **Gentle on the battery:** in power saver (the default), Wi‑Fi is off between
  syncs, and the radio and the panel are never busy at the same time.

## Clock face

| Gesture | Action |
|---|---|
| Tap Left / Right | Previous / next page (up to 4); restarts the rotation timer |
| Tap Middle | Stop or snooze a ringing alarm or timer; otherwise nothing |
| Hold Middle | Open the menu |

**Status line (bottom left):** empty when all is well. It appears only when
something needs attention — joining Wi‑Fi, no connection (`wifi r<code>`, see
*Wi‑Fi power saver* below), waiting for the time — or while
a timer or snooze is counting down. *Show IP address* (web UI › Settings) keeps
the IP there permanently. Page dots appear bottom right when there are two or
more pages.

**Pages** are designed in the web UI (each page holds up to 3 widgets). Their
order there is the order the clock flips and rotates through. Optional
**rotation** moves to the next page every 1, 2, 5, 10, 15, 30 or 60 minutes.

## Alarm or timer ringing

| Gesture | Action |
|---|---|
| Tap any pad | Stop |
| Hold Middle | Snooze 9 minutes (alarms only) |

Ringing stops by itself after 5 minutes. The screen shows a large ALARM or
TIMER card.

## Menu

| Gesture | Action |
|---|---|
| Tap Left / Right | Move up / down (wraps round) |
| Tap Middle | Select, or change the value |
| ↰ in the header + tap Middle | Back (from the top level: close the menu) |
| Hold Middle | Back — optional, *Settings › Hold to back* (on by default) |
| No input for 30 s | Close the menu |

The ↰ is the first position, just above the first item: from the first item,
tap Left once to reach it.

**Entering numbers** (alarm time, timer, volume, night hours): Left / Right =
−/+ 1, hold = −/+ 10, Middle = next field or confirm, hold Middle = cancel.

### Items

The top level follows the original Cosmo II menu — the **cosmolibre** wordmark
in the header, a dot cursor, line icons, letter‑spaced capitals:

| Item | What's inside |
|---|---|
| **Apps** | Rotate on/off · rotate every N minutes · jump to a page |
| **Alarm** | 3 alarms (6:30 / 7:30 / 8:30, off by default): on/off · time · days (every day / weekdays / weekends) |
| **Timer** | 5 / 10 / 15 / 30 minutes or custom; the countdown shows on the face |
| **Settings** | See below |
| **Sync clock** | Fetch the time and weather now (wakes Wi‑Fi if it's asleep) |

**Settings**

| Item | What's inside |
|---|---|
| **Sound** | Volume · touch beep · sync beep · test sound |
| **Night mode** | Quiet hours: no sounds except alarms |
| **Wi‑Fi** | See below |
| **Hold to back** | Whether holding Middle goes back in menus |
| **Info** | Firmware version, uptime, battery, IP, and a QR code for the web UI |
| **Clean screen** | Full refresh to clear ghosting |

**Wi‑Fi**

| Item | What it does |
|---|---|
| Network · IP · signal | Status (shows *Asleep (saver)* while the radio is off) |
| **Mode** | **Saver** (default): Wi‑Fi switches off between syncs. **Always**: stays connected |
| **Connect** | Turns Wi‑Fi on for 15 minutes and opens the **Web UI** screen: *Connecting…*, then the address and a QR code |
| **Setup hotspot** | Opens the *CosmoLibre* hotspot to choose a network (confirm screen) |
| **Web UI** | On / off (see below) |
| **Forget Wi‑Fi** | Erases the saved network and restarts (confirm screen) |

## Wi‑Fi power saver

- After joining and syncing, the radio switches **off**. The clock keeps time on
  its own.
- About every **45 minutes** it wakes, just after a minute change (so it doesn't
  coincide with a screen refresh), re-syncs the time and weather, and switches
  off again — usually within 10–15 seconds.
- If the clock can't join (at start-up, on a wake, or after losing the
  connection), the radio switches **off** between attempts in either mode. It
  tries again after 2, 5, 10, 15 and then every 30 minutes; *Sync clock* or
  *Connect* retries at once.
- While it can't join, the status line shows `wifi r<code>`, where the code is
  the Wi‑Fi disconnect reason (201 = network not found, 15 = wrong password,
  254 = joined but no time server answered). After a failed start-up it also
  shows what the radio could see: `none` (no networks at all), `0/7` (seven
  networks, yours not among them) or `-61 c6` (yours, at −61 dBm on channel 6).
- While the web UI is open in a browser, the clock stays connected.
- *Mode › Always* keeps the old always-connected behaviour.

## Low battery

- When the battery runs low, a full-screen card shows the *cosmolibre*
  wordmark, a battery icon and **RUNNING LOW / PLEASE CHARGE**. Wi‑Fi switches off and the panel isn't refreshed again,
  so that card is what's left on the screen if the battery gives out. Alarms
  and the clock face stop while it's up; an alarm that's already ringing gets
  to finish first.
- Charging brings the reading back up, and the clock restarts by itself.
- **Hold any pad** on the card to ignore the warning and go back to the clock.
  It stays ignored until the battery is charged again or the clock loses
  power.
- Switching on with a flat battery shows the card straight away, without the
  splash screen or a Wi‑Fi join.
- Experimental: "low" is a first guess at the battery reading (see the README's
  *Not there yet*). *Menu › Info* shows the raw reading as `A0 …`.

## Web UI on / off

- **On by default.** The setting survives restarts and firmware updates.
- **Off** stops the web server and withdraws the `cosmolibre.local`
  announcement, so nothing listens on your network. Time and weather still sync.
- It can be switched **off** from the clock or from the web UI (which asks for
  confirmation and explains the next point).
- It can only be switched back **on** from the clock (*Settings › Wi‑Fi › Web
  UI*), so you can't lock yourself out remotely.
- The setup hotspot is separate and always available.

## Wi‑Fi setup page

Joining the *CosmoLibre* hotspot opens a single page: a dropdown of nearby
networks (strongest first, with signal and a lock for secured ones, plus
*Other network…* for hidden ones), a password field with Show/Hide, and
Connect. If the last attempt failed it says why (for example, wrong password).
After saving, the clock restarts and joins.

## Not built yet

- **Alarm chimes:** alarms play a beep pattern for now.
- **Night mode** fewer refreshes overnight (quiet hours already silence sounds).
- **Custom greeting text** (needs text storage).
- **Alarms and timer in the web UI** (currently only on the clock).
