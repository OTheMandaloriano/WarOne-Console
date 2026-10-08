<!-- idiomas -->
<p align="right">
<a href="../../COMANDOS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/COMANDOS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="COMANDOS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/COMANDOS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/COMANDOS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Comandos de administrador

Son 17 comandos. Funcionan de tres maneras, y el resultado es el mismo:

| Dónde | Cómo se escribe |
|---|---|
| En el chat del juego | `/remote pausar` |
| En la pestaña Console | `pausar` o `/remote pausar` |
| En la pestaña Painel | Con el botón correspondiente |

Solo las cuentas de administrador del servidor (logins 1 y 2) pueden usarlos. Cualquier otra cuenta que lo
intente es desconectada por el servidor.

Dentro del juego, `/remote ajuda` los lista todos y `/remote ajuda nombre` explica uno, con ejemplos. Los
nombres de los comandos y las respuestas están en portugués.

<img src="../../imagens/es/console-administrador.jpg" alt="La lista de comandos en la pestaña Console" width="900" />

## Resumen

| Comando | Cómo se escribe | Qué hace |
|---|---|---|
| [`ajuda`](#ajuda) | `/remote ajuda [comando]` | Lista los comandos, o explica uno solo |
| [`pausar`](#pausar-y-soltar) | `/remote pausar` | Detiene a los enemigos de la partida de tu sala |
| [`soltar`](#pausar-y-soltar) | `/remote soltar` | Suelta a los enemigos que estaban detenidos |
| [`item`](#item) | `/remote item texto` | Busca un objeto por su nombre y muestra cómo entregarlo |
| [`giveitem`](#giveitem) | `/remote giveitem apodo objeto tipo valor` | Entrega un objeto a un jugador |
| [`caixas`](#caixas) | `/remote caixas [apodo]` | Muestra el conteo de la garantía de las cajas de un jugador |
| [`premios`](#premios) | `/remote premios caja` | Muestra los premios de una caja y la probabilidad de cada uno |
| [`chances`](#chances) | `/remote chances caja` | Muestra y ajusta la probabilidad de cada premio de una caja |
| [`findachievements`](#logros) | `/remote findachievements texto` | Lista el número y el nombre de los logros que tienen ese texto |
| [`giveachievement`](#logros) | `/remote giveachievement apodo número` | Entrega un logro |
| [`online`](#online) | `/remote online` | Muestra cuántos jugadores están conectados |
| [`kick`](#kick-y-ban) | `/remote kick apodo` | Desconecta al jugador del servidor |
| [`ban`](#kick-y-ban) | `/remote ban apodo` | Bloquea la cuenta del jugador y lo desconecta |
| [`king`](#king) | `/remote king` | Te pasa el mando de la sala |
| [`observer`](#observer) | `/remote observer apodo` | Cambia a un jugador de tu sala entre jugador y observador |
| [`funmap`](#funmap) | `/remote funmap [número]` | Lista las misiones PvE, o cambia la misión de tu sala |
| [`screen`](#screen) | `/remote screen apodo escalaAncho escalaAlto` | Pide dos capturas de la pantalla de un jugador |

También valen `help` y `comandos` en lugar de `ajuda`, `itens` en lugar de `item`, `caixa` en lugar de
`caixas` y `premio` en lugar de `premios`.

## ajuda

```
/remote ajuda
/remote ajuda giveitem
```

`ajuda` significa ayuda. Sin nada más, lista los 17 comandos, una línea para cada uno. Con el nombre de un
comando, explica solo ese y muestra ejemplos listos, con tu apodo en el lugar correcto.

## pausar y soltar

```
/remote pausar
/remote soltar
```

Tienes que estar en la sala, con la partida en curso. Los enemigos se quedan quietos donde están hasta el
`soltar`. Cuando la partida termina, o se carga otra misión, vuelven solos: la pausa solo vale para la
partida en la que se pidió.

La respuesta solo aparece después de que el servidor dedicado confirma. Si no confirma en 3 segundos, la
respuesta es `[Sem resposta]` (sin respuesta): casi siempre el servidor dedicado no se reinició después de
la instalación.

## item

```
/remote item gold
/remote item m249 para
/remote item colete
```

Busca en el nombre en portugués y en el nombre interno, sin importar acentos ni mayúsculas. Cada línea trae
el nombre interno, el nombre en el juego, qué es el objeto y la forma de entregarlo. Muestra hasta 8 por
vez: si sale demasiado, escribe más letras o una palabra más.

En el panel no hace falta: las listas de selección ya buscan por el nombre.

## giveitem

```
/remote giveitem apodo objeto tipo valor
```

Siempre son cuatro partes.

| Parte | Qué escribir |
|---|---|
| `apodo` | El apodo del jugador. `@online` entrega a quien está conectado y `@all` a todas las cuentas |
| `objeto` | El nombre interno del objeto. Para encontrarlo: `/remote item texto`, o la lista de [ITENS.md](../../ITENS.md) |
| `tipo` y `valor` | La forma de la entrega, en la tabla siguiente |

| Tipo | El jugador recibe | Valor |
|---|---|---|
| `d` | El objeto definitivo, con desgaste: se gasta con el uso y se repara en el taller | `0` |
| `u` | El objeto definitivo, sin desgaste | `0` |
| `e` | El objeto durante un plazo | `12h`, `7d` o `1m` (horas, días, meses) |
| `q` | Una cantidad de un objeto que se gasta | la cantidad |

```
/remote giveitem Fulano mg07_gold01_shop d 0            M249 Para Gold definitiva
/remote giveitem Fulano ar01_shop e 7d                  Tavor TAR-21 durante 7 días
/remote giveitem Fulano coin_01 q 5                     5 monedas de resurrección
/remote giveitem Fulano exp_item_01 q 5000              5.000 de experiencia
/remote giveitem @online game_money_item_01 q 10000     10.000 GP a quien está conectado
```

El objeto llega en un máximo de 10 segundos si el jugador está conectado. Si está fuera, queda guardado y
llega cuando entre.

> [!NOTE]
> Repetir `d` para quien ya tiene el objeto suma durabilidad al mismo objeto, y repetir `e` suma plazo.
> Repetir `u` crea un objeto repetido en el inventario: úsalo una sola vez por jugador.

El emulador no entrega Cash por objeto, ni llaves de caja: para esos el comando responde que el objeto no
se entrega por comando, en lugar de decir que lo entregó.

## caixas

```
/remote caixas
/remote caixas Fulano
```

`caixas` significa cajas. Sin apodo, muestra tu conteo. Solo las cajas con arma Gold tienen garantía: el
arma Gold está garantizada en la caja 1000 del mismo tipo, y el conteo vuelve a cero cuando sale. Las demás
cajas no tienen conteo.

## premios

```
/remote premios m249
/remote premios random_box_30
```

Busca la caja por su nombre en portugués o por su nombre interno y lista los premios del más raro al más
común, con la probabilidad de cada uno, calculada con los pesos que usa el sorteo del emulador. Vale para
todas las cajas.

Cada caja entrega un premio de cada grupo. Ganar otra vez un arma definitiva que el jugador ya tiene suma
durabilidad a la misma arma: no aparece un arma nueva en el inventario, y eso suele parecer que no salió
nada.

La tabla de todas las cajas está en [WARBOX.md](../../WARBOX.md).

## chances

```
/remote chances random_box_30
/remote chances restaurar random_box_30
```

`chances` significa probabilidades. Muestra la probabilidad de cada premio de una caja, con el peso original y el
actual, y deja que el equipo la ajuste. Es el comando que usa la pantalla **Probabilidades de las cajas** del panel:
allí se elige la caja, se cambia la probabilidad de un premio (los otros del grupo se ajustan en la misma proporción) y se pulsa **Aplicar en el servidor**.

- El ajuste vale para los próximos sorteos, sin reiniciar el servidor.
- Los archivos del emulador no cambian: el ajuste vive en `admin_chances.json`, junto a los scripts, con quién
  lo cambió y cuándo. `chances restaurar caja` devuelve la caja a lo que trae el juego.
- El valor por defecto sigue siendo el del juego original. Solo las cuentas de administrador pueden usarlo.

## logros

```
/remote findachievements dano
/remote giveachievement Fulano 51
```

`findachievements` encuentra el número de un logro por su nombre, sin importar acentos ni mayúsculas, y
muestra hasta 12 por vez. `giveachievement` lo entrega por número. En lugar del apodo valen `@online` y
`@all`.

## online

```
/remote online
```

## kick y ban

```
/remote kick Fulano
/remote ban Fulano
```

Con `kick` el jugador puede volver a entrar.

> [!WARNING]
> El `ban` dura unos 10 años y no existe un comando para deshacerlo: solo tocando la base de datos.

## king

```
/remote king
```

Pasas a ser el dueño de la sala en la que estás.

## observer

```
/remote observer Fulano
```

Tú y el jugador tienen que estar en la misma sala. Repetir el comando deshace el cambio.

## funmap

```
/remote funmap
/remote funmap 3
```

Sin número, lista las misiones PvE con el número de cada una, en el orden en que el comando las cuenta. Con
el número, cambia la misión de la sala en la que estás. Úsalo antes de iniciar la partida.

Las misiones cambian en el servidor de vez en cuando, y el número de cada una cambia con ellas. En el
panel, la lista de misiones se pide al servidor en el momento en que abres la lista.

## screen

```
/remote screen Fulano 1 1
```

La partida tiene que estar en curso, y el jugador tiene que estar en tu sala. Los dos números son la escala
del ancho y del alto.

> [!NOTE]
> Este emulador solo hace la petición. No recibe ni guarda la imagen.

## Lo que no vale en el chat

El chat del juego no descodifica el apóstrofo ni las comillas, y corta lo que pasa de 110 letras. Por eso
ninguna respuesta de los comandos usa esos signos ni pasa de ese tamaño. Las pruebas comprueban las dos
cosas en todas las respuestas.
