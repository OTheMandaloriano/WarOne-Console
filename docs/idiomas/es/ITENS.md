<!-- idiomas -->
<p align="right">
<a href="../../ITENS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/ITENS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="ITENS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/ITENS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/ITENS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Guía del catálogo de objetos

Esta guía está traducida. El catálogo completo generado conserva los nombres e identificadores tal como aparecen en los datos portugueses del juego: [abrir la lista completa](../../ITENS.md).

## Enviar un objeto

```text
/remote giveitem jugador objeto tipo valor
```

| Tipo | Entrega | Valor |
|---|---|---|
| `d` | Objeto permanente con durabilidad | `0` |
| `e` | Objeto por un plazo | Una duración como `12h`, `7d` o `1m` |
| `q` | Cantidad de un consumible | La cantidad |
| `u` | Objeto permanente sin desgaste | `0`; usar una vez por jugador |

El apodo y el ID deben coincidir con los datos del servidor. Usa `/remote item texto` para buscar por nombre localizado, nombre interno o tipo. La entrega puede tardar hasta 10 segundos; si el jugador está desconectado, queda pendiente hasta que entre.
