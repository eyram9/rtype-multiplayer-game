# Network Protocol Documentation

## Overview

All communications use **UDP** and a **binary protocol**.  
Each message starts with a common header, suivi d’un payload dépendant du type.

---

## Message Header

```cpp
struct MessageHeader {
    uint32_t type;      // Message type (see below)
    uint32_t length;    // Payload length in bytes (excluding header)
    uint32_t timestamp; // Unix timestamp (ms)
};
```

- All integers are encoded in **little-endian**.
- Header size: **12 bytes**

---

## Message Types

| Type ID | Direction         | Name                | Description                        |
|--------:|------------------|---------------------|------------------------------------|
| 1       | Client → Server  | PlayerMovement      | Déplacement du joueur              |
| 2       | Client → Server  | PlayerAction        | Action du joueur (tir, spécial)    |
| 10      | Server → Client  | GameStateUpdate     | Mise à jour du monde               |
| 11      | Server → Client  | SpawnEvent          | Apparition d’entité                |
| 12      | Server → Client  | PlayerDisconnected  | Un joueur a quitté/crashé          |

---

### 1. PlayerMovement (type = 1)

**Client → Server**

| Champ      | Type      | Description         |
|:-----------|:----------|:--------------------|
| playerId   | uint32_t  | Identifiant joueur  |
| dirX       | float     | Direction X         |
| dirY       | float     | Direction Y         |

**Payload size:** 12 bytes

```cpp
struct PlayerMovement {
    uint32_t playerId;
    float dirX;
    float dirY;
};
```

---

### 2. PlayerAction (type = 2)

**Client → Server**

| Champ      | Type      | Description         |
|:-----------|:----------|:--------------------|
| playerId   | uint32_t  | Identifiant joueur  |
| action     | uint8_t   | 0=shoot, 1=special  |

**Payload size:** 5 bytes

```cpp
struct PlayerAction {
    uint32_t playerId;
    uint8_t action;
};
```

---

### 10. GameStateUpdate (type = 10)

**Server → Client**

| Champ         | Type      | Description                |
|:--------------|:----------|:---------------------------|
| entityCount   | uint32_t  | Nombre d’entités           |
| entities[]    | Entity    | Tableau d’entités          |

**Entity:**

| Champ      | Type      | Description         |
|:-----------|:----------|:--------------------|
| id         | uint32_t  | Identifiant         |
| type       | uint8_t   | 0=player,1=enemy... |
| x, y       | float     | Position            |
| hp         | uint16_t  | Points de vie       |

**Payload size:** 4 + N * 15 bytes

```cpp
struct Entity {
    uint32_t id;
    uint8_t type;
    float x;
    float y;
    uint16_t hp;
};
struct GameStateUpdate {
    uint32_t entityCount;
    Entity entities[entityCount];
};
```

---

### 11. SpawnEvent (type = 11)

**Server → Client**

| Champ      | Type      | Description         |
|:-----------|:----------|:--------------------|
| entityId   | uint32_t  | Identifiant entité  |
| type       | uint8_t   | Type (enemy, proj)  |
| x, y       | float     | Position            |

**Payload size:** 13 bytes

```cpp
struct SpawnEvent {
    uint32_t entityId;
    uint8_t type;
    float x;
    float y;
};
```

---

### 12. PlayerDisconnected (type = 12)

**Server → Client**

| Champ      | Type      | Description         |
|:-----------|:----------|:--------------------|
| playerId   | uint32_t  | Identifiant joueur  |

**Payload size:** 4 bytes

```cpp
struct PlayerDisconnected {
    uint32_t playerId;
};
```

---

## Example: Full Message Layout

**PlayerMovement example:**

| Offset | Size | Field         | Value (example) |
|-------:|-----:|:--------------|:---------------|
| 0      | 4    | type          | 1              |
| 4      | 4    | length        | 12             |
| 8      | 4    | timestamp     | ...            |
| 12     | 4    | playerId      | ...            |
| 16     | 4    | dirX          | ...            |
| 20     | 4    | dirY          | ...            |

---

## Error Handling

- Any malformed or unknown message type is ignored.
- If a message is too short or too long, it is discarded.
- The server never crash on bad input.

---

## Notes

- All messages are sent as a single UDP datagram.
- All floats are IEEE 754 (4 bytes).
- All multi-byte fields are little-endian.

---

## Extending the Protocol

Add new message types by incrementing the `type` field and document their payloads here.
