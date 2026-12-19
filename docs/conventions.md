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

## Math

У функции `XM_CALLCONV` есть 6 SIMD-регистров. Обычные типы, `float`, `int`, `bool`, указатели, ссылки, `float3&` - 0 слотов, можно пропустить.

Вектор `XMVECTOR` занимает 1 слот:
- Слоты 1-3 - `FXMVECTOR`
- Слот 4 - `GXMVECTOR`
- Слот 5-6 - `HXMVECTOR`
- Слот 7+ - `CXMVECTOR` (передается по `const&`)

Матрица `XMMATRIX` занимает 4 слота:
- Если до вызова занято 0, 1-2 слота - `FXMMATRIX`
- Если занятно 3+ слотов - `CXMMATRIX` (передается по `const&`)

Если аргументов много и они разные, самое выгодное будет два вектора и матрица (`FXMVECTOR`, `FXMVECTOR`, `FXMMATRIX`), далее в любом порядке `CXMVECTOR`, `CXMMATRIX`.

## Словарь джвика

### World

Живой мир в памяти (владеет entt::registry и управляет жизненным циклом сущностей и иерархией)

### Entity

entt::entity (32 bit int)

### Component

Структура данных

### System

Функция, работающая над World / entt::registry

### Hierarchy (Scene graph)

Компонент на сущности (parent, firstChild, prevSibling, nextSibling)

### Level

Файл на диске (JSON/бинарник), который загружается в World

### RenderView

Внутренние списки для отрисовки внутри engine/renderer

