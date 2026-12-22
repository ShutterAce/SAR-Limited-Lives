# SAR Limited Lives

Limited lives for playable factions allow player spawns or faction slots to be capped, resulting in higher-stakes gameplay.

## Overview

**SAR Limited Lives** adds real consequences to dying. Each playable faction can be given a limited number of lives: a set number of plays per player, a shared pool for the whole faction, or a single life. When a player runs out, they see a short stats screen and are returned to the server list. Built for hardcore and realism servers.

## How It Works

A life is spent when a player spawns, so a voluntary respawn from the pause menu costs one too. A life counts as lost when the character dies (or is downed, if you choose that). Records are tied to the player's Bohemia identity and last until the mission restarts.

### Modes (Set per Faction)

* **`perPlayer`:** Every player gets the same number of plays, first spawn included. A value of `1` is a single life. When a player is out, a new player can take the slot, so the faction stays at full strength while people are waiting.
* **`shared`:** The faction has one pool of lives, first spawns included. Any spawn draws from it. When it is empty, nobody new can spawn and each death removes a player from the field.

---

## Setup

> **Note:** This mod is for scenario authors and server admins who are comfortable working in Workbench. It is **not** plug-and-play.

1. Add the mod to your server and to the scenario.
2. Add `DXTR_LimitedRespawnComponent` to the `GameMode` entity of your scenario.
3. Start the server once. It writes a default config to your server profile:
   ```text
   $profile:DXTR_LimitedRespawn/config.json
   ```
4. Edit the file, add your rules, and restart. The log will list the playable factions it found.

*With no rules in the file, nothing is limited.*

---

## Configuration

### Config Example (`config.json`)

```json
{
  "enabled": true,
  "debugLevel": 1,
  "downedPolicy": "dead",
  "rejoinPolicy": "locked",
  "holdSeconds": 120,
  "statsSeconds": 15,
  "exemptAdmins": false,
  "kickDepleted": true,
  "hintDelaySeconds": 3,
  "factions": [
    "US:perPlayer:10:2",
    "USSR:shared:10:25"
  ]
}
```

### Faction Rules

Each entry in `"factions"` follows the format: `KEY:mode:slots:value`

* **`KEY`:** The faction key, such as `US` or `USSR`. Only playable factions can be limited.
* **`mode`:** `perPlayer` or `shared`.
* **`slots`:** The maximum number of players of that faction on the map at once.
* **`value`:** Plays per player (`perPlayer`) or total lives for the faction (`shared`).

**Examples:**
* `"US:perPlayer:10:2"` — Up to 10 players, 2 plays each.
* `"USSR:shared:10:25"` — Up to 10 players sharing 25 lives.

### Settings Reference

| Setting | Description |
| :--- | :--- |
| `enabled` | Turns the whole system on or off. |
| `downedPolicy` | `"dead"` counts a loss on death. `"incapacitated"` counts it as soon as the player is downed. |
| `rejoinPolicy` | `"locked"` means a player who is out cannot rejoin this match. `"ifSlotFree"` lets them back, with a fresh allotment, only if a slot is open. |
| `holdSeconds` | How long a disconnected player's slot is held. Reconnecting inside this time continues where they left off. Leaving while downed counts as a loss. |
| `statsSeconds` | How long the elimination stats are shown before the kick. |
| `kickDepleted` | Set to `false` to refuse spawns without kicking (useful when testing in Workbench). |
| `exemptAdmins` | Set to `true` to exempt server admins from limits. |
| `hintDelaySeconds` | Wait time (in seconds) before showing the rules hint after a spawn. |
| `debugLevel` | `0` = errors only, `1` = normal, `2` = verbose. |

---

## What Players See

* **First Spawn:** A hint explains the rules for their faction.
* **Subsequent Spawns:** Hints show plays left and display a warning on the final life.
* **Waiting for a Slot:** Players waiting for a free slot are informed why.
* **Elimination:** When a player is out, they see their time survived and plays used, then are kicked to the server browser.

## Notes

* **Server-side logic:** Runs server-side, but clients download the mod to see the hints.
* **Identity tracking:** Player identity comes from the Bohemia account. If unavailable, a temporary key is used and limits last only for that connection.
* **Compatibility:** Extends the spawn check (`CanPlayerSpawn_S`) and calls the original, so other mods that do the same should still work.
* **Kick message:** The kick message shown by the game is generic; the stats screen beforehand explains why.

## Troubleshooting

* Check the server log for lines starting with `[DXTR_LimitedRespawn]`.
* Set `debugLevel` to `2` to see why a player is not tracked.
* A rule is ignored, with a warning, if the faction key is not a playable faction in the scenario.

---

## Disclosure

Contains AI-assisted content.

## License

Copyright (c) 2026 ShutterAce66

This project is licensed under the **Arma Public License Share Alike (APL-SA)**. See the [LICENSE](LICENSE) file or [Bohemia Interactive's License Page](https://www.bohemia.net/community/licenses/arma-public-license-share-alike) for details.