<!-- idiomas -->
<p align="right">
<a href="../../PAINEL.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/PAINEL.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="PAINEL.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/PAINEL.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/PAINEL.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# El panel

La pestaña **Painel** (panel) se arma a partir de un archivo de texto: `ConsoleWarOne\painel.txt`, en la
carpeta del ejecutable del juego. Se edita con el Bloc de notas, se guarda y se pulsa **Recarregar**
(recargar) en la pestaña Painel. No hace falta cerrar el juego.

El panel por defecto está en [dll/dados/painel.txt](../../../dll/dados/painel.txt).

<img src="../../imagens/es/painel.jpg" alt="La pestaña Painel" width="900" />

## Cómo funciona el archivo

Cada línea se convierte en un control. Las partes de la línea se separan con una barra vertical (`|`). Una
línea que empieza por `#` es un comentario. Las palabras clave están en portugués y se escriben tal cual.

| Línea | En qué se convierte |
|---|---|
| `[Título]` | Empieza un grupo de controles |
| `botao \| Etiqueta \| línea de comando \| ayuda` | Un botón que ejecuta la línea |
| `entrega \| Etiqueta \| lista` | La entrega de un objeto a un jugador. La lista es `armas`, `equipamentos` o `itens` |
| `caixa \| Etiqueta \| variable \| apagado \| encendido` | Una casilla. Los dos valores son lo que se escribe en la variable |
| `barra \| Etiqueta \| variable \| mínimo \| máximo \| paso` | Una barra deslizante |
| `lista \| Etiqueta \| variable \| Nombre=valor \| Nombre=valor ...` | Una lista de selección para una variable |
| `texto \| Etiqueta \| variable` | Un campo para escribir el valor |
| `nota \| Un texto cualquiera` | Una línea de texto |

La última parte de una línea, cuando sobra, es la ayuda que aparece al pasar el ratón.

Una línea de comando que empieza por `/remote` va al servidor, como en el chat. Las demás van a la consola
del juego.

## Campos de un botón

Lo que esté entre llaves en la línea de comando se convierte en un campo que hay que rellenar antes de
enviar:

| En la línea | Se convierte en | Ejemplo |
|---|---|---|
| `{apelido}` | Un campo para escribir. El nombre entre las llaves es la pista que aparece dentro | `/remote kick {apelido}` |
| `{caixa:caixas}` | Una lista de selección con búsqueda, tomada de una lista ya preparada | `/remote premios {caixa:caixas}` |
| `{prazo:1d=1 dia,7d=7 dias}` | Una lista de selección con las opciones escritas ahí mismo, en la forma valor=nombre | `/remote giveitem {apelido} booster_03 e {prazo:1d=1 dia,7d=7 dias,1m=1 mês}` |

Las listas preparadas:

| Lista | Qué trae | Cuántos |
|---|---|---|
| `armas` | Las armas, por su nombre en el juego | 350 |
| `equipamentos` | Cascos, chalecos, guantes, calzado y trajes | 171 |
| `itens` | Todo lo que se puede entregar por comando | 922 |
| `caixas` | Las cajas a la venta en la tienda, con el resumen de las probabilidades | 27 |
| `conquistas` | Los logros, por su nombre | 432 |
| `missoes` | Las misiones PvE que el servidor tiene en ese momento | viene del servidor |

Con la lista abierta, escribe una parte del nombre para filtrar. No hacen falta acentos ni mayúsculas, y
dos palabras filtran por las dos.

<img src="../../imagens/es/painel-equipamento-1.jpg" alt="Lista de equipamiento filtrada por la palabra colete (chaleco)" width="900" />

La lista de misiones se pide al servidor cuando abres la lista, sin escribir nada en el chat. Solo llega
con el juego en el lobby y la cuenta de administrador.

<img src="../../imagens/es/painel-missoes.jpg" alt="Lista de misiones" width="900" />

## La entrega de un objeto

La línea `entrega` arma por sí sola los cuatro campos del comando `giveitem`: el apodo, el objeto, la forma
y el valor.

```
entrega | Entregar arma | armas
```

Al elegir el objeto, la forma ya viene rellenada con la que usa la tienda del juego para él. El valor solo
se pide cuando la forma lo necesita:

| Forma | El jugador recibe | Valor |
|---|---|---|
| Definitivo con desgaste | El objeto para siempre; se gasta con el uso y se repara en el taller | no tiene |
| Definitivo sin desgaste | El objeto para siempre | no tiene |
| Por plazo | El objeto durante un tiempo | `12h`, `7d` o `1m` |
| Cantidad | Tantas unidades de un objeto que se gasta | el número |

Pasar el ratón por el botón **Entregar** muestra la línea que se va a enviar.

## Controles de variable

`caixa`, `barra`, `lista` y `texto` muestran el valor que la variable tiene ahora en el juego y cambian la
variable cuando los mueves. El nombre de la variable aparece al lado.

<img src="../../imagens/es/painel-ajustes.jpg" alt="Barras, casillas y listas de variables" width="900" />

El juego no deja cambiar una variable protegida: el panel muestra el control atenuado. La pestaña
**Variáveis** (variables) las lista todas y dice cuáles están protegidas.

## Ejemplos

Un botón que entrega la misma arma a todos los conectados, por un día:

```
botao | Tavor para todos por 1 dia | /remote giveitem @online ar01_shop e 1d
```

Un botón que pide el apodo y la cantidad:

```
botao | Dar moedas de ressurreição | /remote giveitem {apelido} coin_01 q {quantidade}
```

Un grupo de ajustes de imagen:

```
[Imagem]
barra | Campo de visão | cl_fov | 50 | 100 | 1
caixa | Sincronia vertical | r_VSync | 0 | 1
lista | Qualidade geral | sys_spec | Baixa=1 | Média=2 | Alta=3 | Muito alta=4
```

## Cuando una línea está mal

El panel se abre igual. La línea que no entendió aparece en rojo en la parte superior de la pestaña, con
su número en el archivo, y el resto del panel funciona.

## Actualizaciones

El instalador no cambia un panel que hayas editado. Deja el panel por defecto de la versión nueva al lado,
como `painel.padrao.txt`, para que copies lo que quieras. Un panel que nunca se editó se cambia por el de
la versión nueva.
