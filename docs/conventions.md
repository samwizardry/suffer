### Система координат

Right-Handed, Y-Up (`+X` право, `+Y` верх, `-Z` вперёд)

### Winding Order (лицевая грань)

CCW (`frontCounterClockwise = true`)

### Culling

`RasterCullMode::Back`

### Матрицы

Row-Major (`DXC_ARG_PACK_MATRIX_ROW_MAJOR` / `-Zpr`)

### Умножение вектора

Row-Vector: `v' = v * M * V * P`

### NDC / Depth

`X, Y ∈ [-1, 1]`, `Z ∈ [0, 1]`

### Направление Depth

Reversed-Z (`near=1, far=0`, clear `0.0`, `GreaterOrEqual`, format `D32` / `D32S8`).

### UV текстур

`(0, 0)` = Top-Left, `+U` вправо, `+V` вниз

### Единицы и углы

1.0 = 1 метр, в коде радианы (градусы только в UI/конфигах)

### Цвет

В шейдерах Linear; Albedo-текстуры `SRGB`; Normal/Roughness/Metallic `UNORM`