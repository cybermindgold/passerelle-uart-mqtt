# Passerelle UART vers MQTT

Un Arduino Nano mesure une distance et un niveau de fumée, les envoie par liaison série (UART)
à un ESP32-S3, qui les publie en MQTT par Wi-Fi.

```
HC-SR04 ─┐
         ├─ Arduino Nano ── UART 9600 bauds ── ESP32-S3 ── Wi-Fi ── broker MQTT
MQ-2 ────┘
```

Projet de groupe (4 personnes), module Architecture des systèmes embarqués, ENSA Tétouan,
2025-2026, avec Lawpan David Balima, Wend Data Ambdou Rafiou Dao et Yassir Moussa.

**Ma part :** la programmation des deux cartes.

## Fonctionnement

1. L'Arduino lit les capteurs toutes les 2 secondes et envoie une ligne `distance,fumee`.
2. L'ESP32-S3 lit la ligne, sépare les deux valeurs et les publie.
3. Il se reconnecte au Wi-Fi et au broker si la liaison est perdue.

| Sujet MQTT | Contenu |
|---|---|
| `balima/robot/distance` | distance en cm |
| `balima/robot/smoke` | valeur brute du capteur de fumée |
| `balima/robot/status` | message de présence, toutes les 5 secondes |

## Branchements

| Arduino Nano | Vers |
|---|---|
| D9, D8 | HC-SR04 (Trig, Echo) |
| A0 | MQ-2 |
| D11 (TX) | ESP32-S3 GPIO16 (RX), **par un diviseur de tension 5 V vers 3,3 V** |
| D10 (RX) | ESP32-S3 GPIO17 (TX) |
| GND | GND commun |

Voyants de l'ESP32-S3 : GPIO2 (donnée publiée), GPIO4 (Wi-Fi), GPIO5 (erreur MQTT).

## Installation

1. Installer la bibliothèque **PubSubClient** dans l'IDE Arduino.
2. Copier `esp32_s3/secrets.h.example` en `esp32_s3/secrets.h` et y mettre son Wi-Fi.
3. Téléverser `arduino_nano` sur l'Arduino et `esp32_s3` sur l'ESP32-S3.

## Schéma et circuit imprimé

Ils décrivent une version cible avec un ESP32-WROOM-32. Les essais ont été faits avec un ESP32-S3.

![Schéma électronique](docs/schema.jpeg)
![Circuit imprimé](docs/circuit_imprime.jpeg)

## Limites

- Le broker public HiveMQ est utilisé **sans chiffrement ni authentification** : à réserver aux essais.
- Aucun contrôle d'erreur sur les lignes reçues par UART.
