## Assertions

### SUFFER_ASSERT
`SUFFER_ASSERT(x)` - для debug / development сборок проверяет `x`, при `false` -> лог + брейк. Для shipping вырезается (`x` НЕ вычисляется).

### SUFFER_VERIFY 
`SUFFER_VERIFY(f())` - для debug / development сборок вызывает `f()`, при `false` -> лог + брейк. Для shipping вызывает `f()` без проверки.

### SUFFER_UNREACHABLE
`SUFFER_UNREACHABLE()` - для debug / development сборок всегда вызывает лог + брейк. Для shipping подсказка оптимизатору обрезать ветку.
