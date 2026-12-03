# Tables from `driver/analyze5.py` over the valid blocks (b1r1, b2, b3, b4r1), Pixel 4 XL, December 1 and 3, 2026 (UTC)

Made from `raw/`, `thermal/` and `runs.log` in this directory. Configuration A is `model=bge-fp32`, B is `model=bge-fp32+maxTokens=256`. Pixel 4 XL figures; the targets are written for a Pixel 8-class phone.

**Changed on December 2 after the cloud session's review** (`../cloud-review-2026-12-02.md`). The tables up to "Ranges per configuration" are as first committed. The tables from "Memory by phase" on are new: the index-phase memory peak beside the lifecycle peak, charge state per run, thermal status changes, the share of edits over 200 ms, and A and B compared on the same notes. **Regenerated on December 3 with block 4 (`b4r1`)**; the tables for three blocks are in this file's history at `a7d9c32`. Two things to read with the older tables:

- In "by token length", B's `le256` bucket holds 252 edits pooled (63 per run): the 128 edits of notes of 129 to 256 tokens and the 124 of longer ones cut to 256. It is not comparable with A's `le256` (128 edits). The like-for-like comparison is in "edit_total pooled, A and B on the same notes".
- "Readings at status 1" counts Android's thermal status 1 ("light"). The runs record the status, not whether the processor was slowed; the measured fall in throughput is the last column of "Memory by phase".

### Runs

| Run | Config | Opened (phone clock, epoch ms) | Index s | Notes/s | Early / late notes/s | Lifecycle peak KiB (MB) | Samples (boundary) |
|---|---|---|---|---|---|---|---|
| b1r1-A | A | 1796093840233 | 903.9 | 5.53 | 5.98 / 5.22 | 532,689 (545) | 9544 (0) |
| b1r1-B | B | 1796097246504 | 608.8 | 8.21 | 8.78 / 8.02 | 319,178 (327) | 7924 (0) |
| b2-B | B | 1796100879390 | 614.4 | 8.14 | 8.14 / 8.11 | 307,883 (315) | 8038 (1) |
| b2-A | A | 1796103566447 | 900.1 | 5.55 | 5.92 / 5.39 | 556,034 (569) | 9445 (0) |
| b3-A | A | 1796153016576 | 905.9 | 5.52 | 5.87 / 5.44 | 535,672 (549) | 9482 (1) |
| b3-B | B | 1796156585226 | 619.1 | 8.08 | 8.62 / 7.92 | 330,264 (338) | 7928 (0) |
| b4r1-B | B | 1796260943502 | 614.3 | 8.14 | 8.67 / 8.05 | 322,463 (330) | 7897 (0) |
| b4r1-A | A | 1796263428604 | 908.5 | 5.50 | 5.89 / 5.38 | 539,412 (552) | 9501 (0) |

### Latency per run, p50 / p95 ms

| Run | edit_total | edit_save | edit_write | query_embed | query_lexical | query_similar | query_hybrid | Query store notes |
|---|---|---|---|---|---|---|---|---|
| b1r1-A | 129.5 / 631.1 | 109.6 / 624.4 | 9.3 / 46.5 | 20.7 / 45.9 | 17.3 / 28.8 | 110.4 / 146.3 | 134.0 / 163.9 | 5000 |
| b1r1-B | 131.8 / 427.0 | 118.5 / 413.6 | 9.2 / 47.3 | 23.6 / 44.4 | 17.5 / 30.5 | 112.0 / 146.0 | 133.5 / 175.2 | 5000 |
| b2-B | 140.2 / 369.8 | 124.9 / 360.3 | 8.8 / 48.5 | 18.6 / 46.4 | 17.3 / 28.4 | 105.7 / 154.8 | 129.2 / 170.4 | 5000 |
| b2-A | 133.0 / 668.1 | 120.6 / 655.1 | 9.0 / 43.0 | 21.4 / 45.1 | 17.3 / 26.4 | 107.3 / 148.1 | 131.5 / 169.2 | 5000 |
| b3-A | 121.5 / 652.8 | 109.2 / 642.8 | 9.9 / 43.7 | 20.6 / 49.7 | 17.4 / 30.0 | 107.8 / 149.2 | 132.2 / 169.5 | 5000 |
| b3-B | 124.0 / 361.3 | 112.5 / 346.8 | 9.4 / 15.9 | 23.8 / 46.6 | 17.6 / 31.1 | 111.4 / 151.6 | 134.3 / 173.5 | 5000 |
| b4r1-B | 143.6 / 373.0 | 126.6 / 358.1 | 9.6 / 49.5 | 21.2 / 48.7 | 17.1 / 23.6 | 103.9 / 143.9 | 130.6 / 166.3 | 5000 |
| b4r1-A | 141.8 / 673.6 | 123.8 / 656.2 | 9.0 / 44.3 | 23.1 / 50.5 | 17.4 / 30.2 | 109.8 / 153.4 | 132.9 / 171.0 | 5000 |

### edit_total per run by token length and by kind, n: p50 / p95 ms

| Run | le64 | le128 | le256 | gt256 | put | update |
|---|---|---|---|---|---|---|
| b1r1-A | 111: 87.1 / 147.0 | 26: 158.4 / 224.1 | 32: 265.4 / 359.1 | 31: 590.6 / 762.0 | 100: 121.2 / 605.6 | 100: 133.3 / 640.9 |
| b1r1-B | 111: 87.6 / 165.9 | 26: 147.6 / 333.6 | 63: 313.7 / 504.6 | 0: none | 100: 126.8 / 394.5 | 100: 137.1 / 427.0 |
| b2-B | 111: 96.5 / 165.3 | 26: 181.8 / 304.0 | 63: 319.3 / 531.5 | 0: none | 100: 131.5 / 367.6 | 100: 147.9 / 381.5 |
| b2-A | 111: 87.7 / 158.6 | 26: 177.9 / 232.9 | 32: 280.4 / 452.0 | 31: 595.9 / 730.6 | 100: 120.8 / 644.1 | 100: 134.1 / 679.9 |
| b3-A | 111: 88.2 / 144.4 | 26: 157.1 / 220.3 | 32: 281.2 / 357.2 | 31: 591.9 / 720.9 | 100: 105.4 / 624.0 | 100: 138.2 / 654.2 |
| b3-B | 111: 80.8 / 151.0 | 26: 150.7 / 217.8 | 63: 310.7 / 396.9 | 0: none | 100: 114.1 / 350.0 | 100: 131.7 / 361.3 |
| b4r1-B | 111: 97.6 / 179.8 | 26: 181.0 / 368.5 | 63: 319.0 / 417.9 | 0: none | 100: 140.5 / 358.4 | 100: 143.6 / 417.7 |
| b4r1-A | 111: 89.4 / 166.6 | 26: 177.4 / 217.1 | 32: 300.6 / 396.0 | 31: 591.9 / 767.8 | 100: 131.0 / 594.8 | 100: 148.6 / 673.6 |

### Thermal status, skin C and display at each phase start (age of the reading); readings at status 1 or above / all, per phase

| Run | Index start | Queries start | Edits start | index | pause | queries | edits | Display in edits readings |
|---|---|---|---|---|---|---|---|---|
| b1r1-A | 0, 30.8, Awake (2 s) | 0, 36.1, Awake (6 s) | 0, 38.2, Awake (6 s) | 42 / 59 | 7 / 20 | 0 / 4 | 1 / 3 | Awake |
| b1r1-B | 0, 30.8, Awake (2 s) | 0, 35.6, Awake (14 s) | 0, 37.4, Awake (14 s) | 23 / 40 | 5 / 19 | 0 / 4 | 0 / 3 | Awake |
| b2-B | 0, 30.7, Awake (2 s) | 0, 35.7, Awake (4 s) | 0, 38.1, Awake (2 s) | 24 / 40 | 6 / 20 | 0 / 4 | 0 / 2 | Awake |
| b2-A | 0, 30.8, Awake (2 s) | 0, 36.0, Awake (1 s) | 0, 37.9, Awake (15 s) | 43 / 59 | 7 / 20 | 0 / 3 | 0 / 3 | Awake |
| b3-A | 0, 31.4, Awake (2 s) | 0, 36.8, Awake (6 s) | 0, 39.6, Awake (5 s) | 45 / 59 | 11 / 20 | 0 / 4 | 3 / 3 | Awake |
| b3-B | 0, 32.2, Awake (1 s) | 0, 36.6, Awake (8 s) | 0, 38.8, Awake (8 s) | 31 / 40 | 13 / 20 | 0 / 4 | 1 / 2 | Awake |
| b4r1-B | 0, 30.5, Awake (3 s) | 0, 35.1, Awake (6 s) | 0, 37.6, Awake (4 s) | 22 / 40 | 5 / 20 | 0 / 4 | 0 / 2 | Awake |
| b4r1-A | 0, 30.9, Awake (2 s) | 0, 36.6, Awake (9 s) | 0, 38.7, Awake (9 s) | 43 / 59 | 9 / 20 | 0 / 4 | 1 / 3 | Awake |

### Pooled over a configuration's valid runs, n: p50 / p95 ms

| Config | Runs | edit_total | le64 | le128 | le256 | gt256 | put | update | query_embed | query_hybrid | query_lexical | query_similar |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | 4 | 800: 132.4 / 663.8 | 444: 88.3 / 151.3 | 104: 171.8 / 227.3 | 128: 285.4 / 374.8 | 124: 590.7 / 732.3 | 400: 123.0 / 631.1 | 400: 141.8 / 673.7 | 800: 21.5 / 46.9 | 800: 132.3 / 169.9 | 800: 17.4 / 29.4 | 800: 109.1 / 149.6 |
| B | 4 | 800: 136.9 / 382.0 | 444: 89.1 / 165.9 | 104: 171.0 / 318.3 | 252: 317.0 / 454.9 | 0: none | 400: 131.4 / 370.5 | 400: 141.8 / 396.9 | 800: 21.7 / 47.4 | 800: 131.8 / 172.1 | 800: 17.3 / 29.9 | 800: 108.3 / 148.4 |

### Ranges per configuration

| Config | Index s | edit_total p95 ms | Lifecycle peak KiB | Peak against 488,281 KiB |
|---|---|---|---|---|
| A | 900.1 to 908.5 | 631.1 to 673.6 | 532,689 to 556,034 | all above |
| B | 608.8 to 619.1 | 361.3 to 427.0 | 307,883 to 330,264 | all at or below |

### Memory by phase, KiB; the lifecycle peak is the largest of them

| Run | Index-phase peak, `mem_peak_kb` (MB) | pause | queries | edits | Lifecycle peak | Phase of the lifecycle peak | Late against early notes/s |
|---|---|---|---|---|---|---|---|
| b1r1-A | 532,689 (545) | 474,124 | 518,726 | 509,729 | 532,689 | index | 12.7% lower |
| b1r1-B | 318,238 (326) | 292,506 | 319,178 | 316,807 | 319,178 | queries | 8.7% lower |
| b2-B | 307,883 (315) | 277,418 | 307,733 | 297,442 | 307,883 | index | 0.4% lower |
| b2-A | 532,105 (545) | 492,915 | 556,034 | 554,412 | 556,034 | queries | 9.0% lower |
| b3-A | 534,282 (547) | 483,539 | 535,672 | 516,030 | 535,672 | queries | 7.3% lower |
| b3-B | 319,068 (327) | 293,665 | 330,264 | 329,628 | 330,264 | queries | 8.1% lower |
| b4r1-B | 322,463 (330) | 291,076 | 317,684 | 311,899 | 322,463 | index | 7.2% lower |
| b4r1-A | 539,412 (552) | 472,752 | 538,869 | 538,243 | 539,412 | index | 8.7% lower |

### Charge state and battery, from the thermal readings (charge_status 2 is charging, 4 not charging, 5 full)

| Run | Level, first to last reading | Readings by charge_status | Charging readings by phase | Highest battery C |
|---|---|---|---|---|
| b1r1-A | 99 to 98 | 4: 89 | none | 35.0 |
| b1r1-B | 97 to 96 | 4: 69 | none | 34.0 |
| b2-B | 95 to 94 | 4: 69 | none | 34.5 |
| b2-A | 93 to 92 | 4: 88 | none | 35.2 |
| b3-A | 83 to 82 | 4: 89 | none | 36.8 |
| b3-B | 82 to 81 | 2: 2, 4: 67 | pause: 2 | 36.3 |
| b4r1-B | 100 to 100 | 5: 69 | none | 34.7 |
| b4r1-A | 100 to 100 | 5: 89 | none | 36.1 |

### Thermal status changes between successive readings (15 s apart), skin C at the later reading

- status 0 to 1: 13 changes, at 40.0 to 40.7
- status 1 to 0: 8 changes, at 37.6 to 38.1
- coolest reading at status 1: 38.2

### edit_total pooled, A and B on the same notes (grouped by the note's token count under A)

Every run edits the same 200 notes; B's token counts are A's cut to 256.

| Notes, tokens | Edits | A p50 / p95 ms | B p50 / p95 ms | A over 200 ms | B over 200 ms |
|---|---|---|---|---|---|
| 1 to 64 | 444 | 88.3 / 151.3 | 89.1 / 165.9 | 0.5% | 1.4% |
| 65 to 128 | 104 | 171.8 / 227.3 | 171.0 / 318.3 | 23.1% | 36.5% |
| 129 to 256 | 128 | 285.4 / 374.8 | 281.0 / 495.1 | 89.8% | 93.8% |
| over 256 (cut to 256 in B) | 124 | 590.7 / 732.3 | 330.8 / 453.3 | 100.0% | 100.0% |
| all | 800 | 132.4 / 663.8 | 136.9 / 382.0 | 33.1% | 36.0% |

Notes over 128 tokens: 63 of 200 edits per run (31.5%); over 256: 31 (15.5%).

### edit_save, B minus A within a block, for the notes whose input is the same under both (up to 256 tokens)

| Block | Edits | Median of B minus A, ms | B slower by more than 50 ms | A slower by more than 50 ms |
|---|---|---|---|---|
| b1r1 | 169 | +0.9 | 22 | 7 |
| b2 | 169 | +5.3 | 20 | 15 |
| b3 | 169 | -2.6 | 9 | 13 |
| b4r1 | 169 | +2.3 | 21 | 13 |
