# Warbox: o que cada caixa entrega e com que chance

As chances abaixo saem dos arquivos de item do emulador e da regra do sorteio dele. São 84 caixas nos dados;
27 estão à venda na loja. Este arquivo é gerado por `servidor/ferramentas/gerar_lista_de_itens.py`.

## Como uma caixa funciona

- Cada caixa tem um ou mais grupos de prêmios, e entrega **um prêmio de cada grupo**.
- A arma definitiva e a arma Gold ficam no primeiro grupo, junto com a mesma arma por prazo (1 hora, 3 horas,
  1 dia) e outros prêmios. Sair a arma por prazo é o resultado mais comum.
- Ganhar de novo uma arma definitiva que você já tem **não cria outra arma**: soma mais durabilidade à que
  já está no inventário. Por isso a segunda vez parece que não saiu nada.
- **Garantia** só existe nas caixas com arma Gold: depois de 1.000 caixas do mesmo tipo sem a Gold, a
  próxima entrega a Gold, e a contagem volta a zero. As outras caixas não têm garantia nenhuma.
- O jogo não mostra a contagem. `/remote caixas apelido` mostra; `/remote premios nome` lista os prêmios.

## Caixas à venda

| Caixa | Nome interno | Preço | Arma definitiva | Arma Gold |
|---|---|---|---|---|
| Warbox AA-12 | `random_box_12` | 600 GP (520 na compra de 5) | AA-12: 1,98% (1 em 50) | não tem |
| Warbox ACR | `random_box_08` | 2.000 Cash (1.600 na compra de 5) | ACR: 2,00% (1 em 50) | não tem |
| Warbox ACR CQB | `random_box_28` | 2.000 Cash (1.600 na compra de 5) | ACR CQB: 2,00% (1 em 50) | não tem |
| Warbox AK-47 | `random_box_10` | 600 GP (520 na compra de 5) | AK-47: 1,98% (1 em 50) | não tem |
| Warbox AWM | `random_box_14` | 600 GP (520 na compra de 5) | AWM: 1,98% (1 em 50) | não tem |
| Warbox AX-308 | `random_box_29` | 2.000 Cash (1.600 na compra de 5) | Accuracy International AX308: 1,00% (1 em 100) | 0,060% (1 em 1.668), garantida na caixa 1000 |
| Warbox Crye Precision SIX12 | `random_box_24` | 2.000 Cash (1.600 na compra de 5) | Crye Precision SIX12: 2,00% (1 em 50) | não tem |
| Warbox Daewoo K7 | `random_box_16` | 600 GP (520 na compra de 5) | Daewoo K7: 1,98% (1 em 50) | não tem |
| Warbox de Consumíveis | `random_box_17` | 425 GP (325 na compra de 5) | não tem | não tem |
| Warbox Desert Eagle | `random_box_05` | 450 GP (350 na compra de 5) | Desert Eagle: 0,99% (1 em 101) | 0,12% (1 em 842), garantida na caixa 1000 |
| Warbox DSA sa58 spr | `random_box_33` | 2.000 Cash (1.600 na compra de 5) | DSA sa58 spr: 2,00% (1 em 50) | não tem |
| Warbox Fabarm S.A.T. 8 Pro | `random_box_34` | 2.000 Cash (1.600 na compra de 5) | Fabarm S.A.T. 8 Pro: 1,00% (1 em 100) | 0,12% (1 em 834), garantida na caixa 1000 |
| Warbox Glock 18C | `random_box_20` | 1.800 Cash (1.400 na compra de 5) | Glock 18C: 2,00% (1 em 50) | não tem |
| Warbox H&K UMP | `random_box_09` | 2.000 Cash (1.600 na compra de 5) | H&K UMP: 2,00% (1 em 50) | não tem |
| Warbox KA-BAR Kukri | `random_box_19` | 450 GP (350 na compra de 5) | KA-BAR Kukri Machete: 1,98% (1 em 50) | não tem |
| Warbox Katana | `random_box_22` | 1.300 Cash (900 na compra de 5) | Katana: 2,00% (1 em 50) | não tem |
| Warbox M249 Para | `random_box_30` | 2.000 Cash (1.600 na compra de 5) | M249 Para: 1,22% (1 em 82) | 0,073% (1 em 1.368), garantida na caixa 1000 |
| Warbox McMillan CS5 | `random_box_21` | 2.000 Cash (1.600 na compra de 5) | McMillan CS5: 2,00% (1 em 50) | não tem |
| Warbox MG3 | `random_box_23` | 600 GP (520 na compra de 5) | MG3: 1,98% (1 em 50) | não tem |
| Warbox MK 14 EBR | `random_box_11` | 2.000 Cash (1.600 na compra de 5) | MK 14 EBR: 2,00% (1 em 50) | não tem |
| Warbox Mossberg 500 C | `random_box_18` | 2.000 Cash (1.600 na compra de 5) | Mossberg 500 C: 2,00% (1 em 50) | não tem |
| Warbox MP 443 "Grach" | `random_box_26` | 450 GP (350 na compra de 5) | MP-443 Grach: 1,98% (1 em 50) | não tem |
| Warbox Remington 870 RAS | `random_box_27` | 600 GP (520 na compra de 5) | Remington 870 R.A.S.: 1,98% (1 em 50) | não tem |
| Warbox SCAR-L PDW | `random_box_35` | 2.000 Cash (1.600 na compra de 5) | SCAR-L PDW: 1,00% (1 em 100) | 0,12% (1 em 834), garantida na caixa 1000 |
| Warbox SIG Sauer P226 C | `random_box_32` | 1.800 Cash (1.400 na compra de 5) | SIG Sauer P226 C: 2,00% (1 em 50) | não tem |
| Warbox Skorpion vz. 83 | `random_box_31` | 600 GP (520 na compra de 5) | Skorpion vz. 83: 1,98% (1 em 50) | não tem |
| Warbox Type 97 | `random_box_13` | 2.000 Cash (1.600 na compra de 5) | Type 97: 2,00% (1 em 50) | não tem |

## Todos os prêmios, caixa por caixa

<details>
<summary><b>Warbox AA-12</b> (<code>random_box_12</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 78,2% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,9% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| AA-12 | `shg21_shop` | definitivo | 1,98% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,1% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 15,8% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 11,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,5% |
| M84 | `flashbang` | por 3 dias | 10,5% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,5% |

</details>

<details>
<summary><b>Warbox ACR</b> (<code>random_box_08</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Fuzileiro Esquadrão "Paragon" | `soldier_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Fuzileiro | `soldier_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Fuzileiro | `soldier_fbs_23fb_01` | por 1 dia | 18,0% |
| SIG 551 | `ar08_shop` | por 1 dia | 18,0% |
| SIG 551 | `ar08_shop` | por 3 dias | 10,0% |
| ACR | `ar20_shop` | por 1 hora | 8,00% |
| ACR | `ar20_shop` | por 3 horas | 5,00% |
| ACR | `ar20_shop` | por 1 dia | 3,00% |
| ACR | `ar20_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox ACR CQB</b> (<code>random_box_28</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Engenheiro Esquadrão "Paragon" | `engineer_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Engenheiro | `engineer_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Engenheiro | `engineer_fbs_23fb_01` | por 1 dia | 18,0% |
| JS 9mm | `smg30_shop` | por 1 dia | 18,0% |
| JS 9mm | `smg30_shop` | por 3 dias | 10,0% |
| ACR CQB | `smg25_shop` | por 1 hora | 8,00% |
| ACR CQB | `smg25_shop` | por 3 horas | 5,00% |
| ACR CQB | `smg25_shop` | por 1 dia | 3,00% |
| ACR CQB | `smg25_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox AK-47</b> (<code>random_box_10</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 78,2% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,9% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| AK-47 | `ar22_shop` | definitivo | 1,98% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,1% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 15,8% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 11,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,5% |
| M84 | `flashbang` | por 3 dias | 10,5% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,5% |

</details>

<details>
<summary><b>Warbox AWM</b> (<code>random_box_14</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 78,2% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,9% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| AWM | `sr14_shop` | definitivo | 1,98% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,1% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 15,8% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 11,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,5% |
| M84 | `flashbang` | por 3 dias | 10,5% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,5% |

</details>

<details>
<summary><b>Warbox AX-308</b> (<code>random_box_29</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Barrett M107 | `sr15_shop` | por 1 dia | 19,0% |
| Sniper Esquadrão "Paragon" | `sniper_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Sniper | `sniper_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Sniper | `sniper_fbs_23fb_01` | por 1 dia | 18,0% |
| Barrett M107 | `sr15_shop` | por 3 dias | 10,00% |
| Accuracy International AX308 | `sr31_shop` | por 1 hora | 8,00% |
| Accuracy International AX308 | `sr31_shop` | por 3 horas | 5,00% |
| Accuracy International AX308 | `sr31_shop` | por 1 dia | 3,00% |
| Accuracy International AX308 | `sr31_shop` | definitivo | 1,00% |
| AX308 Gold | `sr31_gold01_shop` | definitivo | 0,060%, garantido na caixa 1000 |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 21,6% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 5,76% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox Crye Precision SIX12</b> (<code>random_box_24</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Médico Esquadrão "Paragon" | `medic_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Médico | `medic_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Médico | `medic_fbs_23fb_01` | por 1 dia | 18,0% |
| Cobray Striker | `shg11_shop` | por 1 dia | 18,0% |
| Cobray Striker | `shg11_shop` | por 3 dias | 10,0% |
| Crye Precision SIX12 | `shg32_shop` | por 1 hora | 8,00% |
| Crye Precision SIX12 | `shg32_shop` | por 3 horas | 5,00% |
| Crye Precision SIX12 | `shg32_shop` | por 1 dia | 3,00% |
| Crye Precision SIX12 | `shg32_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox Daewoo K7</b> (<code>random_box_16</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 78,2% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,9% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| Daewoo K7 | `smg14_shop` | definitivo | 1,98% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,1% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 15,8% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 11,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,5% |
| M84 | `flashbang` | por 3 dias | 10,5% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,5% |

</details>

<details>
<summary><b>Warbox de Consumíveis</b> (<code>random_box_17</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,3% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,2% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 16,0% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 10,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,6% |
| M84 | `flashbang` | por 3 dias | 10,6% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,6% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 78,2% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,9% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| Pontos de Experiência | `exp_item_01` | 450 unidades | 1,98% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |

</details>

<details>
<summary><b>Warbox Desert Eagle</b> (<code>random_box_05</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 79,1% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,8% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |
| Desert Eagle | `pt01_default` | definitivo | 0,99% |
| Desert Eagle Gold | `pt01_gold01_shop` | definitivo | 0,12%, garantido na caixa 1000 |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,1% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 15,8% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 11,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,5% |
| M84 | `flashbang` | por 3 dias | 10,5% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,5% |

</details>

<details>
<summary><b>Warbox DSA sa58 spr</b> (<code>random_box_33</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Sniper Esquadrão "Paragon" | `sniper_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Sniper | `sniper_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Sniper | `sniper_fbs_23fb_01` | por 1 dia | 18,0% |
| Barrett M107 | `sr15_shop` | por 1 dia | 18,0% |
| Barrett M107 | `sr15_shop` | por 3 dias | 10,0% |
| DSA sa58 spr | `sr32_shop` | por 1 hora | 8,00% |
| DSA sa58 spr | `sr32_shop` | por 3 horas | 5,00% |
| DSA sa58 spr | `sr32_shop` | por 1 dia | 3,00% |
| DSA sa58 spr | `sr32_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,1% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 13,9% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 13,9% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,1% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,4% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 10,4% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 6,94% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 6,94% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,25% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox Fabarm S.A.T. 8 Pro</b> (<code>random_box_34</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Franchi SPAS-15 | `shg28_shop` | por 1 dia | 19,0% |
| Médico Esquadrão "Paragon" | `medic_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Médico | `medic_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Médico | `medic_fbs_23fb_01` | por 1 dia | 18,0% |
| Franchi SPAS-15 | `shg28_shop` | por 3 dias | 9,99% |
| Fabarm S.A.T. 8 Pro | `shg35_shop` | por 1 hora | 7,99% |
| Fabarm S.A.T. 8 Pro | `shg35_shop` | por 3 horas | 5,00% |
| Fabarm S.A.T. 8 Pro | `shg35_shop` | por 1 dia | 3,00% |
| Fabarm S.A.T. 8 Pro | `shg35_shop` | definitivo | 1,00% |
| Fabarm S.A.T. 8 Pro Gold | `shg35_gold01_shop` | definitivo | 0,12%, garantido na caixa 1000 |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox Glock 18C</b> (<code>random_box_20</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Mateba Autorevolver | `pt26_shop` | por 1 dia | 38,0% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 25,0% |
| Glock 18C | `pt21_shop` | por 1 hora | 20,0% |
| Glock 18C | `pt21_shop` | por 3 horas | 10,0% |
| Glock 18C | `pt21_shop` | por 1 dia | 5,00% |
| Glock 18C | `pt21_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 26,6% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 18,3% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 14,7% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 13,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 9,17% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 9,17% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 8,26% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox H&K UMP</b> (<code>random_box_09</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Engenheiro Esquadrão "Paragon" | `engineer_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Engenheiro | `engineer_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Engenheiro | `engineer_fbs_23fb_01` | por 1 dia | 18,0% |
| JS 9mm | `smg30_shop` | por 1 dia | 18,0% |
| JS 9mm | `smg30_shop` | por 3 dias | 10,0% |
| H&K UMP | `smg17_shop` | por 1 hora | 8,00% |
| H&K UMP | `smg17_shop` | por 3 horas | 5,00% |
| H&K UMP | `smg17_shop` | por 1 dia | 3,00% |
| H&K UMP | `smg17_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox KA-BAR Kukri</b> (<code>random_box_19</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 78,2% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,9% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| KA-BAR Kukri Machete | `kn07` | definitivo | 1,98% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,1% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 15,8% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 11,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,5% |
| M84 | `flashbang` | por 3 dias | 10,5% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,5% |

</details>

<details>
<summary><b>Warbox Katana</b> (<code>random_box_22</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| KA-BAR Utility Knife | `kn06` | por 1 dia | 38,0% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 25,0% |
| Katana | `kn13` | por 1 hora | 20,0% |
| Katana | `kn13` | por 3 horas | 10,0% |
| Katana | `kn13` | por 1 dia | 5,00% |
| Katana | `kn13` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 25,2% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 17,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 17,4% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 13,0% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 9,57% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 8,70% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 8,70% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 69,6% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 21,7% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 4,35% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 4,35% |

</details>

<details>
<summary><b>Warbox M249 Para</b> (<code>random_box_30</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| SIG 551 | `ar08_shop` | por 1 dia | 23,1% |
| Fuzileiro Esquadrão "Paragon" | `soldier_fbs_usf_01` | por 1 dia | 21,9% |
| C.S.F. Fuzileiro | `soldier_fbs_cf_01` | por 1 dia | 21,9% |
| SIG 551 | `ar08_shop` | por 3 dias | 12,2% |
| M249 Para | `mg07_shop` | por 1 hora | 9,75% |
| M249 Para | `mg07_shop` | por 3 horas | 6,09% |
| M249 Para | `mg07_shop` | por 1 dia | 3,66% |
| M249 Para | `mg07_shop` | definitivo | 1,22% |
| M249 Para Gold | `mg07_gold01_shop` | definitivo | 0,073%, garantido na caixa 1000 |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 21,6% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 5,76% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox McMillan CS5</b> (<code>random_box_21</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Sniper Esquadrão "Paragon" | `sniper_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Sniper | `sniper_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Sniper | `sniper_fbs_23fb_01` | por 1 dia | 18,0% |
| Barrett M107 | `sr15_shop` | por 1 dia | 18,0% |
| Barrett M107 | `sr15_shop` | por 3 dias | 10,0% |
| McMillan CS5 | `sr09_shop` | por 1 hora | 8,00% |
| McMillan CS5 | `sr09_shop` | por 3 horas | 5,00% |
| McMillan CS5 | `sr09_shop` | por 1 dia | 3,00% |
| McMillan CS5 | `sr09_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox MG3</b> (<code>random_box_23</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 78,2% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,9% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| MG3 | `mg09_shop` | definitivo | 1,98% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,1% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 15,8% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 11,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,5% |
| M84 | `flashbang` | por 3 dias | 10,5% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,5% |

</details>

<details>
<summary><b>Warbox MK 14 EBR</b> (<code>random_box_11</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Sniper Esquadrão "Paragon" | `sniper_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Sniper | `sniper_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Sniper | `sniper_fbs_23fb_01` | por 1 dia | 18,0% |
| Barrett M107 | `sr15_shop` | por 1 dia | 18,0% |
| Barrett M107 | `sr15_shop` | por 3 dias | 10,0% |
| MK 14 EBR | `sr13_shop` | por 1 hora | 8,00% |
| MK 14 EBR | `sr13_shop` | por 3 horas | 5,00% |
| MK 14 EBR | `sr13_shop` | por 1 dia | 3,00% |
| MK 14 EBR | `sr13_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,1% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 13,9% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 13,9% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,1% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,4% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 10,4% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 6,94% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 6,94% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,25% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox Mossberg 500 C</b> (<code>random_box_18</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Médico Esquadrão "Paragon" | `medic_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Médico | `medic_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Médico | `medic_fbs_23fb_01` | por 1 dia | 18,0% |
| Cobray Striker | `shg11_shop` | por 1 dia | 18,0% |
| Cobray Striker | `shg11_shop` | por 3 dias | 10,0% |
| Mossberg 500 C | `shg08_shop` | por 1 hora | 8,00% |
| Mossberg 500 C | `shg08_shop` | por 3 horas | 5,00% |
| Mossberg 500 C | `shg08_shop` | por 1 dia | 3,00% |
| Mossberg 500 C | `shg08_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox MP 443 "Grach"</b> (<code>random_box_26</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 78,2% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,9% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| MP-443 Grach | `pt27_shop` | definitivo | 1,98% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,1% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 15,8% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 11,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,5% |
| M84 | `flashbang` | por 3 dias | 10,5% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,5% |

</details>

<details>
<summary><b>Warbox Remington 870 RAS</b> (<code>random_box_27</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 78,2% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,9% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| Remington 870 R.A.S. | `shg33_shop` | definitivo | 1,98% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,1% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 15,8% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 11,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,5% |
| M84 | `flashbang` | por 3 dias | 10,5% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,5% |

</details>

<details>
<summary><b>Warbox SCAR-L PDW</b> (<code>random_box_35</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| JS 9mm | `smg30_shop` | por 1 dia | 19,0% |
| Engenheiro Esquadrão "Paragon" | `engineer_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Engenheiro | `engineer_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Engenheiro | `engineer_fbs_23fb_01` | por 1 dia | 18,0% |
| JS 9mm | `smg30_shop` | por 3 dias | 9,99% |
| SCAR-L PDW | `smg31_shop` | por 1 hora | 7,99% |
| SCAR-L PDW | `smg31_shop` | por 3 horas | 5,00% |
| SCAR-L PDW | `smg31_shop` | por 1 dia | 3,00% |
| SCAR-L PDW | `smg31_shop` | definitivo | 1,00% |
| SCAR-L PDW Gold | `smg31_gold01_shop` | definitivo | 0,12%, garantido na caixa 1000 |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox SIG Sauer P226 C</b> (<code>random_box_32</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Mateba Autorevolver | `pt26_shop` | por 1 dia | 38,0% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 25,0% |
| SIG Sauer P226 C | `pt14_shop` | por 1 hora | 20,0% |
| SIG Sauer P226 C | `pt14_shop` | por 3 horas | 10,0% |
| SIG Sauer P226 C | `pt14_shop` | por 1 dia | 5,00% |
| SIG Sauer P226 C | `pt14_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 26,6% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 18,3% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 14,7% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 13,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 9,17% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 9,17% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 8,26% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox Skorpion vz. 83</b> (<code>random_box_31</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 78,2% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,9% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| Skorpion vz. 83 | `smg16_shop` | definitivo | 1,98% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,1% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 15,8% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 11,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,5% |
| M84 | `flashbang` | por 3 dias | 10,5% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,5% |

</details>

<details>
<summary><b>Warbox Type 97</b> (<code>random_box_13</code>)</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Fuzileiro Esquadrão "Paragon" | `soldier_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Fuzileiro | `soldier_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Fuzileiro | `soldier_fbs_23fb_01` | por 1 dia | 18,0% |
| SIG 551 | `ar08_shop` | por 1 dia | 18,0% |
| SIG 551 | `ar08_shop` | por 3 dias | 10,0% |
| Type 97 | `ar16_shop` | por 1 hora | 8,00% |
| Type 97 | `ar16_shop` | por 1 dia | 5,00% |
| Type 97 | `ar16_shop` | por 3 horas | 3,00% |
| Type 97 | `ar16_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,1% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 13,9% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 13,9% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,1% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,4% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 10,4% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 6,94% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 6,94% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,25% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Bonus Warbox 1</b> (<code>random_box_bonus_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Tavor CTAR-21 | `smg10_shop` | por 1 dia | 10,3% |
| XM8 Compact | `smg08_shop` | por 1 dia | 10,0% |
| Type 97 | `ar16_shop` | por 1 dia | 10,0% |
| FN SCAR-H | `ar11_shop` | por 1 dia | 10,0% |
| MK 14 EBR | `sr13_shop` | por 1 dia | 10,0% |
| H&K UMP | `smg17_shop` | por 1 dia | 10,0% |
| AS50 | `sr04_shop` | por 1 dia | 10,0% |
| USAS-12 | `shg05_shop` | por 1 dia | 10,0% |
| Mossberg 500 C | `shg08_shop` | por 1 dia | 10,0% |
| Saiga Bullpup | `shg07_shop` | por 1 dia | 9,67% |

</details>

<details>
<summary><b>Bonus Warbox 10</b> (<code>random_box_bonus_10</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Dragunov SR Jungle | `sr02_camo03_shop` | por 1 dia | 25,8% |
| H&K MP7 Jungle | `smg01_camo03_shop` | por 1 dia | 25,0% |
| Cobray Striker Jungle | `shg11_camo03_shop` | por 1 dia | 25,0% |
| H&K G36K Jungle | `ar06_camo03_shop` | por 1 dia | 24,2% |

</details>

<details>
<summary><b>Bonus Warbox 11</b> (<code>random_box_bonus_11</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| SIG 550 City | `sr22_camo04_shop` | por 1 dia | 25,8% |
| Kriss super V City | `smg03_camo04_shop` | por 1 dia | 25,0% |
| Hawk Pump City | `shg12_camo04_shop` | por 1 dia | 25,0% |
| AK-103 City | `ar04_camo04_shop` | por 1 dia | 24,2% |

</details>

<details>
<summary><b>Bonus Warbox 12</b> (<code>random_box_bonus_12</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Saiga Shiny metal set | `shg03_camo05_shop` | por 1 dia | 25,8% |
| Dragunov SR Shiny metal set | `sr02_camo05_shop` | por 1 dia | 25,0% |
| AK-9 Shiny metal set | `smg06_camo05_shop` | por 1 dia | 25,0% |
| AK-103 Shiny metal set | `ar04_camo05_shop` | por 1 dia | 24,2% |

</details>

<details>
<summary><b>Bonus Warbox 13</b> (<code>random_box_bonus_13</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M16 SPR Custom U.S. set | `sr23_camo07_shop` | por 1 dia | 25,8% |
| M4 CQB U.S. set | `smg13_camo07_shop` | por 1 dia | 25,0% |
| Remington Model 870 U.S. set | `shg01_camo07_shop` | por 1 dia | 25,0% |
| M4A1 U.S. set | `ar02_camo07_shop` | por 1 dia | 24,2% |

</details>

<details>
<summary><b>Bonus Warbox 2</b> (<code>random_box_bonus_02</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Daewoo K7 | `smg14_shop` | por 2 dias | 25,8% |
| AWM | `sr14_shop` | por 2 dias | 25,0% |
| AK-47 | `ar22_shop` | por 2 dias | 25,0% |
| AA-12 | `shg21_shop` | por 2 dias | 24,2% |

</details>

<details>
<summary><b>Bonus Warbox 3</b> (<code>random_box_bonus_03</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Nagant M1895 | `pt24_shop` | por 2 dias | 15,4% |
| Beretta M9 | `pt07_shop` | por 2 dias | 15,4% |
| Steyr M9A1 | `pt06_shop` | por 2 dias | 15,4% |
| H&K USP | `pt03_shop` | por 2 dias | 15,4% |
| COLT Python Elite | `pt02_shop` | por 2 dias | 15,4% |
| Desert Eagle | `pt01_default` | por 2 dias | 15,0% |
| Glock 18C | `pt21_shop` | por 2 dias | 4,23% |
| Stechkin APS | `pt10_shop` | por 2 dias | 3,85% |

</details>

<details>
<summary><b>Bonus Warbox 4</b> (<code>random_box_bonus_04</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Capacete de Sapador | `soldier_helmet_04` | por 1 dia | 9,72% |
| Capacete de Sapador | `sniper_helmet_02` | por 1 dia | 9,72% |
| Capacete de Sapador | `medic_helmet_05` | por 1 dia | 9,72% |
| Capacete de Sapador | `engineer_helmet_04` | por 1 dia | 9,44% |
| Colete "Diamon-II" | `engineer_vest_02` | por 1 dia | 8,33% |
| Colete "Arma-II" | `medic_vest_01` | por 1 dia | 8,33% |
| Colete "Atlant" | `sniper_vest_01` | por 1 dia | 8,33% |
| Colete "Gladiator-II" | `soldier_vest_01` | por 1 dia | 8,33% |
| Capacete Superior | `medic_helmet_04` | por 1 dia | 7,22% |
| Capacete Superior | `engineer_helmet_05` | por 1 dia | 6,94% |
| Capacete Superior | `soldier_helmet_06` | por 1 dia | 6,94% |
| Capacete Superior | `sniper_helmet_04` | por 1 dia | 6,94% |

</details>

<details>
<summary><b>Bonus Warbox 5</b> (<code>random_box_bonus_05</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Luvas de corpo a corpo | `shared_hands_03` | por 1 dia | 15,8% |
| Luvas de Médico | `medic_hands_01` | por 1 dia | 14,0% |
| Colete "Diamon-II" | `engineer_vest_02` | por 1 dia | 14,0% |
| Colete "Arma-II" | `medic_vest_01` | por 1 dia | 14,0% |
| Colete "Atlant" | `sniper_vest_01` | por 1 dia | 14,0% |
| Colete "Gladiator-II" | `soldier_vest_01` | por 1 dia | 14,0% |
| Luvas de Combate | `shared_hands_04` | por 1 dia | 7,44% |
| Luvas de Kevlar | `shared_hands_05` | por 1 dia | 6,98% |

</details>

<details>
<summary><b>Bonus Warbox 6</b> (<code>random_box_bonus_06</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Calçados de Corrida | `shared_shoes_04` | por 1 dia | 9,72% |
| Calçados Silenciosos | `shared_shoes_06` | por 1 dia | 9,44% |
| Calçados de Sapador | `sniper_shoes_01` | por 1 dia | 8,33% |
| Calçados de Espião | `shared_shoes_07` | por 1 dia | 8,33% |
| Calçados Rápidos | `shared_shoes_02` | por 1 dia | 8,33% |
| Galochas | `medic_shoes_02` | por 1 dia | 8,33% |
| Colete "Diamon-II" | `engineer_vest_02` | por 1 dia | 8,33% |
| Colete "Arma-II" | `medic_vest_01` | por 1 dia | 8,33% |
| Colete "Atlant" | `sniper_vest_01` | por 1 dia | 8,33% |
| Colete "Gladiator-II" | `soldier_vest_01` | por 1 dia | 8,33% |
| Calçados Leves | `shared_shoes_05` | por 1 dia | 7,22% |
| Calçados Rápidos | `shared_shoes_02` | por 1 dia | 6,94% |

</details>

<details>
<summary><b>Bonus Warbox 7</b> (<code>random_box_bonus_07</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| (sem nome) | `mg01_crown_shop` | por 1 dia | 11,5% |
| ACR Crown | `ar20_crown_shop` | por 1 dia | 11,1% |
| FN SCAR-H Crown | `ar11_crown_shop` | por 1 dia | 11,1% |
| SPAS-12 Crown | `shg06_crown_shop` | por 1 dia | 11,1% |
| Saiga Bullpup Crown | `shg07_crown_shop` | por 1 dia | 11,1% |
| Kriss super V Crown | `smg03_crown_shop` | por 1 dia | 11,1% |
| Tavor CTAR-21 Crown | `smg10_crown_shop` | por 1 dia | 11,1% |
| Daewoo K1 Crown | `smg12_crown_shop` | por 1 dia | 11,1% |
| AS50 Crown | `sr04_crown_shop` | por 1 dia | 10,7% |

</details>

<details>
<summary><b>Bonus Warbox 8</b> (<code>random_box_bonus_08</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Type 97 China set | `ar16_camo06_shop` | por 1 dia | 25,8% |
| Hawk Pump China set | `shg12_camo06_shop` | por 1 dia | 25,0% |
| QBU-88 China set | `sr30_camo06_shop` | por 1 dia | 25,0% |
| JS 9mm China set | `smg30_camo06_shop` | por 1 dia | 24,2% |

</details>

<details>
<summary><b>Bonus Warbox 9</b> (<code>random_box_bonus_09</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| AWM de Inverno | `sr14_camo02_shop` | por 1 dia | 25,8% |
| Saiga de Inverno | `shg03_camo02_shop` | por 1 dia | 25,0% |
| H&K MP5 de Inverno | `smg04_camo02_shop` | por 1 dia | 25,0% |
| M4A1 de Inverno | `ar02_camo02_shop` | por 1 dia | 24,2% |

</details>

<details>
<summary><b>BRONZE CASE</b> (<code>warcase_zsd01_free_bronze_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M1911A1 | `pt16_shop` | por 1 dia | 36,7% |
| S&W Survival Tanto Blade | `kn10` | por 1 dia | 33,3% |
| Kriss super V City | `smg03_camo04_shop` | por 1 dia | 30,0% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Luvas de Engenheiro | `engineer_hands_01` | por 6 horas | 27,5% |
| Luvas de Médico | `medic_hands_01` | por 6 horas | 25,0% |
| Luvas Multiuso | `sniper_hands_01` | por 6 horas | 25,0% |
| Luvas de Fuzileiro | `soldier_hands_03` | por 6 horas | 22,5% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 50 unidades | 56,5% |
| MOEDA "GP" | `game_money_item_01` | 200 unidades | 15,1% |
| MOEDA "GP" | `game_money_item_01` | 650 unidades | 9,45% |
| MOEDA "GP" | `game_money_item_01` | 1.000 unidades | 9,45% |
| Granada de Nocaute | `explosivegrenade02_c` | 1 unidade | 3,78% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 2,84% |
| Moeda "Crown" | `crown_money_item_01` | 5 unidades | 0,95% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 0,95% |
| Moeda "Crown" | `crown_money_item_01` | 15 unidades | 0,57% |
| Moeda "Crown" | `crown_money_item_01` | 30 unidades | 0,38% |

</details>

<details>
<summary><b>Bônus de Promoção para Experientes</b> (<code>random_box_rank_02</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Moeda de ressurreição | `coin_01` | 2 unidades | 96,1% |
| Moeda de ressurreição | `coin_01` | 3 unidades | 3,92% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| VSS Vintorez | `sr01_shop` | por 7 dias | 4,17% |
| FN P90 | `smg09_shop` | por 7 dias | 2,08% |
| Anakon Semi-Auto shotgun | `shg30_shop` | por 7 dias | 2,08% |
| AS-"VAL" | `ar23_shop` | por 7 dias | 2,08% |
| CheyTac M200 | `sr08_shop` | por 7 dias | 2,08% |
| Beretta MX4 Storm | `smg26_shop` | por 7 dias | 2,08% |
| USAS-12 | `shg05_shop` | por 7 dias | 2,08% |
| SIG 551 | `ar08_shop` | por 7 dias | 2,08% |
| QBU-88 | `sr30_shop` | por 7 dias | 2,08% |
| MPA 10SST-X | `smg15_shop` | por 7 dias | 2,08% |
| Cobray Striker | `shg11_shop` | por 7 dias | 2,08% |
| XM8 | `ar05_shop` | por 7 dias | 2,08% |
| Barrett M98B | `sr16_shop` | por 7 dias | 2,08% |
| SIG 552 | `smg23_shop` | por 7 dias | 2,08% |
| Kel-Tec Shotgun | `shg13_shop` | por 7 dias | 2,08% |
| AUG A3 H_bar | `mg08_shop` | por 7 dias | 2,08% |
| VSS Vintorez | `sr01_shop` | por 3 dias | 2,08% |
| FN P90 | `smg09_shop` | por 3 dias | 2,08% |
| Anakon Semi-Auto shotgun | `shg30_shop` | por 3 dias | 2,08% |
| AS-"VAL" | `ar23_shop` | por 3 dias | 2,08% |
| CheyTac M200 | `sr08_shop` | por 3 dias | 2,08% |
| Beretta MX4 Storm | `smg26_shop` | por 3 dias | 2,08% |
| USAS-12 | `shg05_shop` | por 3 dias | 2,08% |
| SIG 551 | `ar08_shop` | por 3 dias | 2,08% |
| QBU-88 | `sr30_shop` | por 3 dias | 2,08% |
| MPA 10SST-X | `smg15_shop` | por 3 dias | 2,08% |
| Cobray Striker | `shg11_shop` | por 3 dias | 2,08% |
| XM8 | `ar05_shop` | por 3 dias | 2,08% |
| Barrett M98B | `sr16_shop` | por 3 dias | 2,08% |
| SIG 552 | `smg23_shop` | por 3 dias | 2,08% |
| Kel-Tec Shotgun | `shg13_shop` | por 3 dias | 2,08% |
| AUG A3 H_bar | `mg08_shop` | por 3 dias | 2,08% |
| VSS Vintorez | `sr01_shop` | por 6 horas | 2,08% |
| FN P90 | `smg09_shop` | por 6 horas | 2,08% |
| Anakon Semi-Auto shotgun | `shg30_shop` | por 6 horas | 2,08% |
| AS-"VAL" | `ar23_shop` | por 6 horas | 2,08% |
| CheyTac M200 | `sr08_shop` | por 6 horas | 2,08% |
| Beretta MX4 Storm | `smg26_shop` | por 6 horas | 2,08% |
| USAS-12 | `shg05_shop` | por 6 horas | 2,08% |
| SIG 551 | `ar08_shop` | por 6 horas | 2,08% |
| QBU-88 | `sr30_shop` | por 6 horas | 2,08% |
| MPA 10SST-X | `smg15_shop` | por 6 horas | 2,08% |
| Cobray Striker | `shg11_shop` | por 6 horas | 2,08% |
| XM8 | `ar05_shop` | por 6 horas | 2,08% |
| Barrett M98B | `sr16_shop` | por 6 horas | 2,08% |
| SIG 552 | `smg23_shop` | por 6 horas | 2,08% |
| Kel-Tec Shotgun | `shg13_shop` | por 6 horas | 2,08% |
| AUG A3 H_bar | `mg08_shop` | por 6 horas | 0,000% |

</details>

<details>
<summary><b>Bônus de Promoção para Novatos</b> (<code>random_box_rank_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Moeda de ressurreição | `coin_01` | 1 unidade | 63,3% |
| Moeda de ressurreição | `coin_01` | 2 unidades | 36,7% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Barrett M98B | `sr16_shop` | por 3 dias | 2,80% |
| QBU-88 | `sr30_shop` | por 3 dias | 2,80% |
| B&T MP-9 | `smg24_shop` | por 3 dias | 2,80% |
| Cobray Striker | `shg11_shop` | por 3 dias | 2,80% |
| XM8 | `ar05_shop` | por 3 dias | 2,80% |
| SIG 552 | `smg23_shop` | por 3 dias | 2,80% |
| Kel-Tec Shotgun | `shg13_shop` | por 3 dias | 2,80% |
| AUG A3 H_bar | `mg08_shop` | por 3 dias | 2,80% |
| M16 SPR Custom | `sr23_shop` | por 3 dias | 2,80% |
| M4 CQB | `smg13_shop` | por 3 dias | 2,80% |
| SPAS-12 | `shg06_shop` | por 3 dias | 2,80% |
| Daewoo K3 | `mg03_shop` | por 3 dias | 2,80% |
| QBU-88 | `sr30_shop` | por 1 dia | 2,80% |
| B&T MP-9 | `smg24_shop` | por 1 dia | 2,80% |
| Cobray Striker | `shg11_shop` | por 1 dia | 2,80% |
| XM8 | `ar05_shop` | por 1 dia | 2,80% |
| SIG 552 | `smg23_shop` | por 1 dia | 2,80% |
| Kel-Tec Shotgun | `shg13_shop` | por 1 dia | 2,80% |
| AUG A3 H_bar | `mg08_shop` | por 1 dia | 2,80% |
| M16 SPR Custom | `sr23_shop` | por 1 dia | 2,80% |
| M4 CQB | `smg13_shop` | por 1 dia | 2,80% |
| SPAS-12 | `shg06_shop` | por 1 dia | 2,80% |
| Daewoo K3 | `mg03_shop` | por 1 dia | 2,80% |
| QBU-88 | `sr30_shop` | por 3 horas | 2,80% |
| B&T MP-9 | `smg24_shop` | por 3 horas | 2,80% |
| Cobray Striker | `shg11_shop` | por 3 horas | 2,80% |
| XM8 | `ar05_shop` | por 3 horas | 2,80% |
| SIG 552 | `smg23_shop` | por 3 horas | 2,80% |
| Kel-Tec Shotgun | `shg13_shop` | por 3 horas | 2,80% |
| AUG A3 H_bar | `mg08_shop` | por 3 horas | 2,80% |
| M16 SPR Custom | `sr23_shop` | por 3 horas | 2,80% |
| M4 CQB | `smg13_shop` | por 3 horas | 2,80% |
| SPAS-12 | `shg06_shop` | por 3 horas | 2,80% |
| Barrett M98B | `sr16_shop` | por 1 dia | 2,52% |
| Barrett M98B | `sr16_shop` | por 3 horas | 2,52% |
| Daewoo K3 | `mg03_shop` | por 3 horas | 2,52% |

</details>

<details>
<summary><b>Bônus de Promoção para os Melhores</b> (<code>random_box_rank_04</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Moeda de ressurreição | `coin_01` | 8 unidades | 38,5% |
| Moeda de ressurreição | `coin_01` | 7 unidades | 30,8% |
| Moeda de ressurreição | `coin_01` | 10 unidades | 15,4% |
| Moeda de ressurreição | `coin_01` | 9 unidades | 15,4% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| VSS Vintorez | `sr01_shop` | por 30 dias | 4,17% |
| Anakon Semi-Auto shotgun | `shg30_shop` | por 30 dias | 4,17% |
| CheyTac M200 | `sr08_shop` | por 30 dias | 4,17% |
| Anakon Semi-Auto shotgun | `shg30_shop` | por 14 dias | 4,17% |
| CheyTac M200 | `sr08_shop` | por 14 dias | 4,17% |
| Anakon Semi-Auto shotgun | `shg30_shop` | por 7 dias | 4,17% |
| FN P90 | `smg09_shop` | por 30 dias | 2,08% |
| AS-"VAL" | `ar23_shop` | por 30 dias | 2,08% |
| Beretta MX4 Storm | `smg26_shop` | por 30 dias | 2,08% |
| USAS-12 | `shg05_shop` | por 30 dias | 2,08% |
| SIG 551 | `ar08_shop` | por 30 dias | 2,08% |
| B&T MP-9 | `smg24_shop` | por 30 dias | 2,08% |
| FN F2000 | `ar10_shop` | por 30 dias | 2,08% |
| Barrett M98B | `sr16_shop` | por 30 dias | 2,08% |
| Calico M960A | `smg05_shop` | por 30 dias | 2,08% |
| Kel-Tec Shotgun | `shg13_shop` | por 30 dias | 2,08% |
| Famas F1 | `ar13_shop` | por 30 dias | 2,08% |
| VSS Vintorez | `sr01_shop` | por 14 dias | 2,08% |
| FN P90 | `smg09_shop` | por 14 dias | 2,08% |
| AS-"VAL" | `ar23_shop` | por 14 dias | 2,08% |
| Beretta MX4 Storm | `smg26_shop` | por 14 dias | 2,08% |
| USAS-12 | `shg05_shop` | por 14 dias | 2,08% |
| SIG 551 | `ar08_shop` | por 14 dias | 2,08% |
| B&T MP-9 | `smg24_shop` | por 14 dias | 2,08% |
| FN F2000 | `ar10_shop` | por 14 dias | 2,08% |
| Barrett M98B | `sr16_shop` | por 14 dias | 2,08% |
| Calico M960A | `smg05_shop` | por 14 dias | 2,08% |
| Kel-Tec Shotgun | `shg13_shop` | por 14 dias | 2,08% |
| Famas F1 | `ar13_shop` | por 14 dias | 2,08% |
| VSS Vintorez | `sr01_shop` | por 7 dias | 2,08% |
| FN P90 | `smg09_shop` | por 7 dias | 2,08% |
| AS-"VAL" | `ar23_shop` | por 7 dias | 2,08% |
| Beretta MX4 Storm | `smg26_shop` | por 7 dias | 2,08% |
| USAS-12 | `shg05_shop` | por 7 dias | 2,08% |
| SIG 551 | `ar08_shop` | por 7 dias | 2,08% |
| B&T MP-9 | `smg24_shop` | por 7 dias | 2,08% |
| FN F2000 | `ar10_shop` | por 7 dias | 2,08% |
| Barrett M98B | `sr16_shop` | por 7 dias | 2,08% |
| Calico M960A | `smg05_shop` | por 7 dias | 2,08% |
| Kel-Tec Shotgun | `shg13_shop` | por 7 dias | 2,08% |
| Famas F1 | `ar13_shop` | por 7 dias | 2,08% |
| CheyTac M200 | `sr08_shop` | por 7 dias | 2,08% |

</details>

<details>
<summary><b>Bônus de Promoção para Profissionais</b> (<code>random_box_rank_03</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Moeda de ressurreição | `coin_01` | 5 unidades | 25,0% |
| Moeda de ressurreição | `coin_01` | 4 unidades | 25,0% |
| Moeda de ressurreição | `coin_01` | 7 unidades | 16,7% |
| Moeda de ressurreição | `coin_01` | 6 unidades | 16,7% |
| Moeda de ressurreição | `coin_01` | 3 unidades | 16,7% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| VSS Vintorez | `sr01_shop` | por 7 dias | 4,17% |
| Anakon Semi-Auto shotgun | `shg30_shop` | por 7 dias | 4,17% |
| CheyTac M200 | `sr08_shop` | por 7 dias | 4,17% |
| Anakon Semi-Auto shotgun | `shg30_shop` | por 5 dias | 4,17% |
| CheyTac M200 | `sr08_shop` | por 5 dias | 4,17% |
| Anakon Semi-Auto shotgun | `shg30_shop` | por 3 dias | 4,17% |
| FN P90 | `smg09_shop` | por 7 dias | 2,08% |
| AS-"VAL" | `ar23_shop` | por 7 dias | 2,08% |
| Beretta MX4 Storm | `smg26_shop` | por 7 dias | 2,08% |
| USAS-12 | `shg05_shop` | por 7 dias | 2,08% |
| SIG 551 | `ar08_shop` | por 7 dias | 2,08% |
| B&T MP-9 | `smg24_shop` | por 7 dias | 2,08% |
| FN F2000 | `ar10_shop` | por 7 dias | 2,08% |
| Barrett M98B | `sr16_shop` | por 7 dias | 2,08% |
| Calico M960A | `smg05_shop` | por 7 dias | 2,08% |
| Kel-Tec Shotgun | `shg13_shop` | por 7 dias | 2,08% |
| Famas F1 | `ar13_shop` | por 7 dias | 2,08% |
| VSS Vintorez | `sr01_shop` | por 5 dias | 2,08% |
| FN P90 | `smg09_shop` | por 5 dias | 2,08% |
| AS-"VAL" | `ar23_shop` | por 5 dias | 2,08% |
| Beretta MX4 Storm | `smg26_shop` | por 5 dias | 2,08% |
| USAS-12 | `shg05_shop` | por 5 dias | 2,08% |
| SIG 551 | `ar08_shop` | por 5 dias | 2,08% |
| B&T MP-9 | `smg24_shop` | por 5 dias | 2,08% |
| FN F2000 | `ar10_shop` | por 5 dias | 2,08% |
| Barrett M98B | `sr16_shop` | por 5 dias | 2,08% |
| Calico M960A | `smg05_shop` | por 5 dias | 2,08% |
| Kel-Tec Shotgun | `shg13_shop` | por 5 dias | 2,08% |
| Famas F1 | `ar13_shop` | por 5 dias | 2,08% |
| VSS Vintorez | `sr01_shop` | por 3 dias | 2,08% |
| FN P90 | `smg09_shop` | por 3 dias | 2,08% |
| AS-"VAL" | `ar23_shop` | por 3 dias | 2,08% |
| Beretta MX4 Storm | `smg26_shop` | por 3 dias | 2,08% |
| USAS-12 | `shg05_shop` | por 3 dias | 2,08% |
| SIG 551 | `ar08_shop` | por 3 dias | 2,08% |
| B&T MP-9 | `smg24_shop` | por 3 dias | 2,08% |
| FN F2000 | `ar10_shop` | por 3 dias | 2,08% |
| Barrett M98B | `sr16_shop` | por 3 dias | 2,08% |
| Calico M960A | `smg05_shop` | por 3 dias | 2,08% |
| Kel-Tec Shotgun | `shg13_shop` | por 3 dias | 2,08% |
| Famas F1 | `ar13_shop` | por 3 dias | 2,08% |
| CheyTac M200 | `sr08_shop` | por 3 dias | 2,08% |

</details>

<details>
<summary><b>Caixa especial recompensa</b> (<code>random_box_sm_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Katana | `kn13` | por 1 dia | 20,0% |
| Glock 18C | `pt21_shop` | por 1 dia | 10,0% |
| McMillan CS5 | `sr09_shop` | por 1 dia | 10,0% |
| MK 14 EBR | `sr13_shop` | por 1 dia | 10,0% |
| H&K UMP | `smg17_shop` | por 1 dia | 10,0% |
| ACR CQB | `smg25_shop` | por 1 dia | 10,0% |
| Mossberg 500 C | `shg08_shop` | por 1 dia | 10,0% |
| Crye Precision SIX12 | `shg32_shop` | por 1 dia | 10,0% |
| Type 97 | `ar16_shop` | por 1 dia | 10,0% |
| ACR | `ar20_shop` | por 1 dia | 0,000% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 100 unidades | 59,8% |
| MOEDA "GP" | `game_money_item_01` | 400 unidades | 16,0% |
| MOEDA "GP" | `game_money_item_01` | 750 unidades | 10,0% |
| MOEDA "GP" | `game_money_item_01` | 1.000 unidades | 10,0% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 3,00% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 1,20% |

</details>

<details>
<summary><b>ELITE BRONZE CASE</b> (<code>warcase_zsd01_key_bronze_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Katana Mk.60 Mod | `kn13_zsd02` | por 1 dia | 36,7% |
| MK14 EBR Mk.60 Mod | `sr13_zsd01_shop` | por 1 dia | 33,3% |
| M60E4 Mk.60 Mod | `mg12_zsd01_shop` | por 1 dia | 30,0% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| KA-BAR Utility Knife | `kn06` | por 12 horas | 36,7% |
| Calçados anticlaymore | `soldier_shoes_02` | por 12 horas | 33,3% |
| Colete "Titan-II" | `shared_vest_07` | por 12 horas | 30,0% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 150 unidades | 52,7% |
| MOEDA "GP" | `game_money_item_01` | 300 unidades | 14,1% |
| MOEDA "GP" | `game_money_item_01` | 750 unidades | 8,82% |
| MOEDA "GP" | `game_money_item_01` | 2.000 unidades | 8,82% |
| Granada de Nocaute | `explosivegrenade02_c` | 1 unidade | 3,53% |
| Moeda "Crown" | `crown_money_item_01` | 5 unidades | 2,65% |
| MOEDA "GP" | `game_money_item_01` | 5.000 unidades | 2,65% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 1,76% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 1,76% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 0,88% |
| Moeda "Crown" | `crown_money_item_01` | 15 unidades | 0,88% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 0,88% |
| Moeda "Crown" | `crown_money_item_01` | 30 unidades | 0,53% |

</details>

<details>
<summary><b>ELITE GOLD CASE</b> (<code>warcase_zsd01_key_gold_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Katana Mk.60 Mod | `kn13_zsd02` | por 3 dias | 23,8% |
| JS 9mm Mk.60 Mod | `smg30_zsd01_shop` | por 3 dias | 23,8% |
| FCG-R3 K1 | `rg01_shop` | por 3 dias | 21,4% |
| Katana Mk.60 Mod | `kn13_zsd02` | por 7 dias | 11,9% |
| JS 9mm Mk.60 Mod | `smg30_zsd01_shop` | por 7 dias | 11,9% |
| FCG-R3 K1 | `rg01_shop` | por 7 dias | 7,14% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Stechkin APS | `pt10_shop` | por 12 horas | 27,5% |
| Glock 18C Platinum | `pt21_camo01_shop` | por 12 horas | 25,0% |
| Calçados Deslizantes | `shared_shoes_08` | por 12 horas | 25,0% |
| Colete "Gidra-II" | `soldier_vest_02` | por 12 horas | 22,5% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 200 unidades | 50,3% |
| MOEDA "GP" | `game_money_item_01` | 900 unidades | 13,4% |
| MOEDA "GP" | `game_money_item_01` | 1.500 unidades | 8,40% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 8,40% |
| Moeda "Crown" | `crown_money_item_01` | 10 unidades | 5,04% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 3,36% |
| Moeda "Crown" | `crown_money_item_01` | 25 unidades | 2,52% |
| MOEDA "GP" | `game_money_item_01` | 9.000 unidades | 2,52% |
| Granada de Nocaute | `explosivegrenade02_c` | 6 unidades | 1,68% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 1,68% |
| Moeda de ressurreição | `coin_01` | 3 unidades | 1,01% |
| Moeda "Crown" | `crown_money_item_01` | 50 unidades | 0,84% |
| MOEDA "GP" | `game_money_item_01` | 20.000 unidades | 0,84% |

</details>

<details>
<summary><b>ELITE SILVER CASE</b> (<code>warcase_zsd01_key_silver_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Katana Mk.60 Mod | `kn13_zsd02` | por 1 dia | 23,8% |
| Saiga Bullpap Mk.60 Mod | `shg07_zsd01_shop` | por 1 dia | 23,8% |
| M32A1 | `gl01_shop` | por 1 dia | 21,4% |
| Katana Mk.60 Mod | `kn13_zsd02` | por 3 dias | 11,9% |
| Saiga Bullpap Mk.60 Mod | `shg07_zsd01_shop` | por 3 dias | 11,9% |
| M32A1 | `gl01_shop` | por 3 dias | 7,14% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Army Knife | `kn04` | por 12 horas | 27,5% |
| Beretta M93R | `pt15_shop` | por 12 horas | 25,0% |
| Luvas Multiuso | `sniper_hands_01` | por 12 horas | 25,0% |
| Colete "Arma" | `shared_vest_02` | por 12 horas | 22,5% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 150 unidades | 49,8% |
| MOEDA "GP" | `game_money_item_01` | 500 unidades | 13,3% |
| MOEDA "GP" | `game_money_item_01` | 1.000 unidades | 8,33% |
| MOEDA "GP" | `game_money_item_01` | 2.000 unidades | 8,33% |
| Moeda "Crown" | `crown_money_item_01` | 5 unidades | 5,83% |
| Granada de Nocaute | `explosivegrenade02_c` | 2 unidades | 3,33% |
| Moeda "Crown" | `crown_money_item_01` | 15 unidades | 2,50% |
| MOEDA "GP" | `game_money_item_01` | 7.000 unidades | 2,50% |
| Granada de Nocaute | `explosivegrenade02_c` | 4 unidades | 1,67% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 1,67% |
| Moeda de ressurreição | `coin_01` | 2 unidades | 1,00% |
| Moeda "Crown" | `crown_money_item_01` | 30 unidades | 0,83% |
| MOEDA "GP" | `game_money_item_01` | 15.000 unidades | 0,83% |

</details>

<details>
<summary><b>GOLD CASE</b> (<code>warcase_zsd01_free_gold_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| SIG 550 City | `sr22_camo04_shop` | por 3 dias | 27,5% |
| Kriss super V City | `smg03_camo04_shop` | por 3 dias | 25,0% |
| Hawk Pump City | `shg12_camo04_shop` | por 3 dias | 25,0% |
| AK-103 City | `ar04_camo04_shop` | por 3 dias | 22,5% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Colete "Diamon-II" | `engineer_vest_02` | por 12 horas | 27,5% |
| Colete "Arma-II" | `medic_vest_01` | por 12 horas | 25,0% |
| Colete "Atlant" | `sniper_vest_01` | por 12 horas | 25,0% |
| Colete "Gladiator-II" | `soldier_vest_01` | por 12 horas | 22,5% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 150 unidades | 52,7% |
| MOEDA "GP" | `game_money_item_01` | 300 unidades | 14,1% |
| MOEDA "GP" | `game_money_item_01` | 750 unidades | 8,82% |
| MOEDA "GP" | `game_money_item_01` | 2.000 unidades | 8,82% |
| Granada de Nocaute | `explosivegrenade02_c` | 1 unidade | 3,53% |
| Moeda "Crown" | `crown_money_item_01` | 5 unidades | 2,65% |
| MOEDA "GP" | `game_money_item_01` | 5.000 unidades | 2,65% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 1,76% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 1,76% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 0,88% |
| Moeda "Crown" | `crown_money_item_01` | 15 unidades | 0,88% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 0,88% |
| Moeda "Crown" | `crown_money_item_01` | 30 unidades | 0,53% |

</details>

<details>
<summary><b>Recompensa Especial Cibernética (Difícil)</b> (<code>random_box_zsd_03</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Dreadful Cleaver | `kn15_hlw01` | por 1 dia | 13,6% |
| Katana Anti-Ciborgue | `kn13_zsd01` | por 1 dia | 13,6% |
| Stechkin APS Anti-Ciborgue | `pt10_hlw01_shop` | por 1 dia | 13,6% |
| Máscara de Ciborgue | `shared_helmet_zsd_01` | por 1 dia | 13,0% |
| Dreadful Cleaver | `kn15_hlw01` | por 3 dias | 8,15% |
| Katana Anti-Ciborgue | `kn13_zsd01` | por 3 dias | 8,15% |
| Stechkin APS Anti-Ciborgue | `pt10_hlw01_shop` | por 3 dias | 8,15% |
| Máscara de Ciborgue | `shared_helmet_zsd_01` | por 3 dias | 8,15% |
| Dreadful Cleaver | `kn15_hlw01` | por 7 dias | 3,80% |
| Katana Anti-Ciborgue | `kn13_zsd01` | por 7 dias | 3,26% |
| Stechkin APS Anti-Ciborgue | `pt10_hlw01_shop` | por 7 dias | 3,26% |
| Máscara de Ciborgue | `shared_helmet_zsd_01` | por 7 dias | 3,26% |

</details>

<details>
<summary><b>Recompensa Especial Cibernética (Fácil)</b> (<code>random_box_zsd_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| H&K G36 MG Anti-Ciborgue | `mg06_hlw01_shop` | por 7 dias | 9,65% |
| H&K G36 MG Anti-Ciborgue | `mg06_hlw01_shop` | por 3 dias | 9,65% |
| H&K SL8 Anti-Ciborgue | `sr06_hlw01_shop` | por 1 dia | 9,65% |
| SPAS-12 Anti-Ciborgue | `shg06_hlw01_shop` | por 1 dia | 9,65% |
| H&K G36 MG Anti-Ciborgue | `mg06_hlw01_shop` | por 1 dia | 9,65% |
| H&K G36C Anti-Ciborgue | `smg07_hlw01_shop` | por 1 dia | 9,65% |
| H&K G36K Anti-Ciborgue | `ar06_hlw01_shop` | por 1 dia | 9,27% |
| H&K SL8 Anti-Ciborgue | `sr06_hlw01_shop` | por 3 dias | 5,79% |
| SPAS-12 Anti-Ciborgue | `shg06_hlw01_shop` | por 3 dias | 5,79% |
| H&K G36C Anti-Ciborgue | `smg07_hlw01_shop` | por 3 dias | 5,79% |
| H&K G36K Anti-Ciborgue | `ar06_hlw01_shop` | por 3 dias | 5,79% |
| H&K SL8 Anti-Ciborgue | `sr06_hlw01_shop` | por 7 dias | 2,70% |
| SPAS-12 Anti-Ciborgue | `shg06_hlw01_shop` | por 7 dias | 2,32% |
| H&K G36C Anti-Ciborgue | `smg07_hlw01_shop` | por 7 dias | 2,32% |
| H&K G36K Anti-Ciborgue | `ar06_hlw01_shop` | por 7 dias | 2,32% |

</details>

<details>
<summary><b>Recompensa Especial Cibernética (Normal)</b> (<code>random_box_zsd_02</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| H&K G36 MG Anti-Ciborgue | `mg06_hlw01_shop` | por 7 dias | 9,65% |
| H&K G36 MG Anti-Ciborgue | `mg06_hlw01_shop` | por 3 dias | 9,65% |
| H&K SL8 Anti-Ciborgue | `sr06_hlw01_shop` | por 1 dia | 9,65% |
| SPAS-12 Anti-Ciborgue | `shg06_hlw01_shop` | por 1 dia | 9,65% |
| H&K G36 MG Anti-Ciborgue | `mg06_hlw01_shop` | por 1 dia | 9,65% |
| H&K G36C Anti-Ciborgue | `smg07_hlw01_shop` | por 1 dia | 9,65% |
| H&K G36K Anti-Ciborgue | `ar06_hlw01_shop` | por 1 dia | 9,27% |
| H&K SL8 Anti-Ciborgue | `sr06_hlw01_shop` | por 3 dias | 5,79% |
| SPAS-12 Anti-Ciborgue | `shg06_hlw01_shop` | por 3 dias | 5,79% |
| H&K G36C Anti-Ciborgue | `smg07_hlw01_shop` | por 3 dias | 5,79% |
| H&K G36K Anti-Ciborgue | `ar06_hlw01_shop` | por 3 dias | 5,79% |
| H&K SL8 Anti-Ciborgue | `sr06_hlw01_shop` | por 7 dias | 2,70% |
| SPAS-12 Anti-Ciborgue | `shg06_hlw01_shop` | por 7 dias | 2,32% |
| H&K G36C Anti-Ciborgue | `smg07_hlw01_shop` | por 7 dias | 2,32% |
| H&K G36K Anti-Ciborgue | `ar06_hlw01_shop` | por 7 dias | 2,32% |

</details>

<details>
<summary><b>Recompensa Especial da Missão Emboscada</b> (<code>random_box_rw_02</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| AWM de Inverno | `sr14_camo02_shop` | por 1 dia | 9,62% |
| Saiga de Inverno | `shg03_camo02_shop` | por 1 dia | 9,62% |
| H&K MP5 de Inverno | `smg04_camo02_shop` | por 1 dia | 9,62% |
| M4A1 de Inverno | `ar02_camo02_shop` | por 1 dia | 9,13% |
| McMillan CS5 | `sr09_shop` | por 1 hora | 4,81% |
| MK 14 EBR | `sr13_shop` | por 1 hora | 4,81% |
| H&K UMP | `smg17_shop` | por 1 hora | 4,81% |
| ACR CQB | `smg25_shop` | por 1 hora | 4,81% |
| Mossberg 500 C | `shg08_shop` | por 1 hora | 4,81% |
| Crye Precision SIX12 | `shg32_shop` | por 1 hora | 4,81% |
| Type 97 | `ar16_shop` | por 1 hora | 4,81% |
| ACR | `ar20_shop` | por 1 hora | 4,81% |
| McMillan CS5 | `sr09_shop` | por 3 horas | 2,40% |
| MK 14 EBR | `sr13_shop` | por 3 horas | 2,40% |
| H&K UMP | `smg17_shop` | por 3 horas | 2,40% |
| ACR CQB | `smg25_shop` | por 3 horas | 2,40% |
| Mossberg 500 C | `shg08_shop` | por 3 horas | 2,40% |
| Crye Precision SIX12 | `shg32_shop` | por 3 horas | 2,40% |
| Type 97 | `ar16_shop` | por 3 horas | 2,40% |
| ACR | `ar20_shop` | por 3 horas | 2,40% |
| McMillan CS5 | `sr09_shop` | por 1 dia | 0,96% |
| MK 14 EBR | `sr13_shop` | por 1 dia | 0,48% |
| H&K UMP | `smg17_shop` | por 1 dia | 0,48% |
| ACR CQB | `smg25_shop` | por 1 dia | 0,48% |
| Mossberg 500 C | `shg08_shop` | por 1 dia | 0,48% |
| Crye Precision SIX12 | `shg32_shop` | por 1 dia | 0,48% |
| Type 97 | `ar16_shop` | por 1 dia | 0,48% |
| ACR | `ar20_shop` | por 1 dia | 0,48% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 22,2% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 21,1% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 16,7% |
| Mina Terrestre | `claymoreexplosive04_c` | 5 unidades | 16,7% |
| Granada de Nocaute | `explosivegrenade02_c` | 10 unidades | 12,2% |
| Mina Terrestre | `claymoreexplosive04_c` | 10 unidades | 11,1% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Moeda "Crown" | `crown_money_item_01` | 50 unidades | 37,0% |
| Moeda "Crown" | `crown_money_item_01` | 75 unidades | 25,0% |
| Moeda "Crown" | `crown_money_item_01` | 100 unidades | 12,5% |
| Moeda "Crown" | `crown_money_item_01` | 125 unidades | 10,0% |
| Moeda "Crown" | `crown_money_item_01` | 150 unidades | 7,50% |
| Moeda "Crown" | `crown_money_item_01` | 175 unidades | 5,00% |
| Moeda "Crown" | `crown_money_item_01` | 200 unidades | 3,00% |

</details>

<details>
<summary><b>Recompensa Especial da Missão Maratona</b> (<code>random_box_rw_04</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Fuzileiro do Esquadrão "Ártico" | `soldier_fbs_wntr_01` | por 7 dias | 18,3% |
| Sniper Esquadrão "Ártico" | `sniper_fbs_wntr_01` | por 7 dias | 18,3% |
| Médico Esquadrão "Ártico" | `medic_fbs_wntr_01` | por 7 dias | 18,3% |
| Engenheiro Esquadrão "Ártico" | `engineer_fbs_wntr_01` | por 7 dias | 17,7% |
| Fuzileiro do Esquadrão "Ártico" | `soldier_fbs_wntr_01` | por 15 dias | 6,10% |
| Sniper Esquadrão "Ártico" | `sniper_fbs_wntr_01` | por 15 dias | 6,10% |
| Médico Esquadrão "Ártico" | `medic_fbs_wntr_01` | por 15 dias | 6,10% |
| Engenheiro Esquadrão "Ártico" | `engineer_fbs_wntr_01` | por 15 dias | 6,10% |
| Fuzileiro do Esquadrão "Ártico" | `soldier_fbs_wntr_01` | por 30 dias | 1,22% |
| Sniper Esquadrão "Ártico" | `sniper_fbs_wntr_01` | por 30 dias | 0,61% |
| Médico Esquadrão "Ártico" | `medic_fbs_wntr_01` | por 30 dias | 0,61% |
| Engenheiro Esquadrão "Ártico" | `engineer_fbs_wntr_01` | por 30 dias | 0,61% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| AUG A3 H_bar de Inverno | `mg08_camo02_shop` | por 7 dias | 8,06% |
| XM8 Sharpshooter de Inverno | `sr05_camo02_shop` | por 7 dias | 8,06% |
| FN P90 de Inverno | `smg09_camo02_shop` | por 7 dias | 8,06% |
| Benelli Nova tactical de Inverno | `shg15_camo02_shop` | por 7 dias | 8,06% |
| AWM de Inverno | `sr14_camo02_shop` | por 7 dias | 8,06% |
| Saiga de Inverno | `shg03_camo02_shop` | por 7 dias | 8,06% |
| H&K MP5 de Inverno | `smg04_camo02_shop` | por 7 dias | 8,06% |
| M4A1 de Inverno | `ar02_camo02_shop` | por 7 dias | 8,06% |
| AUG A3 9mm XS de Inverno | `smg11_camo02_shop` | por 7 dias | 8,06% |
| MC 255 12 de Inverno | `shg10_camo02_shop` | por 7 dias | 8,06% |
| CALICO M9551 de Inverno | `ar07_camo02_shop` | por 7 dias | 8,06% |
| CheyTac M200 de Inverno | `sr08_camo02_shop` | por 7 dias | 7,66% |
| McMillan CS5 | `sr09_shop` | por 7 dias | 0,81% |
| MK 14 EBR | `sr13_shop` | por 7 dias | 0,40% |
| H&K UMP | `smg17_shop` | por 7 dias | 0,40% |
| ACR CQB | `smg25_shop` | por 7 dias | 0,40% |
| Mossberg 500 C | `shg08_shop` | por 7 dias | 0,40% |
| Crye Precision SIX12 | `shg32_shop` | por 7 dias | 0,40% |
| Type 97 | `ar16_shop` | por 7 dias | 0,40% |
| ACR | `ar20_shop` | por 7 dias | 0,40% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Moeda "Crown" | `crown_money_item_01` | 75 unidades | 37,0% |
| Moeda "Crown" | `crown_money_item_01` | 100 unidades | 25,0% |
| Moeda "Crown" | `crown_money_item_01` | 150 unidades | 12,5% |
| Moeda "Crown" | `crown_money_item_01` | 175 unidades | 10,0% |
| Moeda "Crown" | `crown_money_item_01` | 200 unidades | 7,50% |
| Moeda "Crown" | `crown_money_item_01` | 250 unidades | 5,00% |
| Moeda "Crown" | `crown_money_item_01` | 300 unidades | 3,00% |

</details>

<details>
<summary><b>Recompensa Especial da Missão Ponta de Lança</b> (<code>random_box_rw_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| AUG A3 9mm XS de Inverno | `smg11_camo02_shop` | por 1 dia | 9,62% |
| MC 255 12 de Inverno | `shg10_camo02_shop` | por 1 dia | 9,62% |
| CALICO M9551 de Inverno | `ar07_camo02_shop` | por 1 dia | 9,62% |
| CheyTac M200 de Inverno | `sr08_camo02_shop` | por 1 dia | 9,13% |
| McMillan CS5 | `sr09_shop` | por 1 hora | 4,81% |
| MK 14 EBR | `sr13_shop` | por 1 hora | 4,81% |
| H&K UMP | `smg17_shop` | por 1 hora | 4,81% |
| ACR CQB | `smg25_shop` | por 1 hora | 4,81% |
| Mossberg 500 C | `shg08_shop` | por 1 hora | 4,81% |
| Crye Precision SIX12 | `shg32_shop` | por 1 hora | 4,81% |
| Type 97 | `ar16_shop` | por 1 hora | 4,81% |
| ACR | `ar20_shop` | por 1 hora | 4,81% |
| McMillan CS5 | `sr09_shop` | por 3 horas | 2,40% |
| MK 14 EBR | `sr13_shop` | por 3 horas | 2,40% |
| H&K UMP | `smg17_shop` | por 3 horas | 2,40% |
| ACR CQB | `smg25_shop` | por 3 horas | 2,40% |
| Mossberg 500 C | `shg08_shop` | por 3 horas | 2,40% |
| Crye Precision SIX12 | `shg32_shop` | por 3 horas | 2,40% |
| Type 97 | `ar16_shop` | por 3 horas | 2,40% |
| ACR | `ar20_shop` | por 3 horas | 2,40% |
| McMillan CS5 | `sr09_shop` | por 1 dia | 0,96% |
| MK 14 EBR | `sr13_shop` | por 1 dia | 0,48% |
| H&K UMP | `smg17_shop` | por 1 dia | 0,48% |
| ACR CQB | `smg25_shop` | por 1 dia | 0,48% |
| Mossberg 500 C | `shg08_shop` | por 1 dia | 0,48% |
| Crye Precision SIX12 | `shg32_shop` | por 1 dia | 0,48% |
| Type 97 | `ar16_shop` | por 1 dia | 0,48% |
| ACR | `ar20_shop` | por 1 dia | 0,48% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Sapper shovel de Inverno | `kn05_camo02` | por 1 hora | 28,2% |
| Sapper shovel de Inverno | `kn05_camo02` | por 5 horas | 26,8% |
| Sapper shovel de Inverno | `kn05_camo02` | por 1 dia | 21,1% |
| KA-BAR Kukri Machete | `kn07` | por 1 dia | 14,1% |
| Katana | `kn13` | por 3 horas | 7,04% |
| Katana | `kn13` | por 1 dia | 2,82% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Moeda "Crown" | `crown_money_item_01` | 50 unidades | 37,0% |
| Moeda "Crown" | `crown_money_item_01` | 75 unidades | 25,0% |
| Moeda "Crown" | `crown_money_item_01` | 100 unidades | 12,5% |
| Moeda "Crown" | `crown_money_item_01` | 125 unidades | 10,0% |
| Moeda "Crown" | `crown_money_item_01` | 150 unidades | 7,50% |
| Moeda "Crown" | `crown_money_item_01` | 175 unidades | 5,00% |
| Moeda "Crown" | `crown_money_item_01` | 200 unidades | 3,00% |

</details>

<details>
<summary><b>Recompensa Especial da Missão Ponta de Lança</b> (<code>random_box_vc_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| AUG A3 9mm XS de Inverno | `smg11_camo02_shop` | por 1 dia | 9,62% |
| MC 255 12 de Inverno | `shg10_camo02_shop` | por 1 dia | 9,62% |
| CALICO M9551 de Inverno | `ar07_camo02_shop` | por 1 dia | 9,62% |
| CheyTac M200 de Inverno | `sr08_camo02_shop` | por 1 dia | 9,13% |
| McMillan CS5 | `sr09_shop` | por 1 hora | 4,81% |
| MK 14 EBR | `sr13_shop` | por 1 hora | 4,81% |
| H&K UMP | `smg17_shop` | por 1 hora | 4,81% |
| ACR CQB | `smg25_shop` | por 1 hora | 4,81% |
| Mossberg 500 C | `shg08_shop` | por 1 hora | 4,81% |
| Crye Precision SIX12 | `shg32_shop` | por 1 hora | 4,81% |
| Type 97 | `ar16_shop` | por 1 hora | 4,81% |
| ACR | `ar20_shop` | por 1 hora | 4,81% |
| McMillan CS5 | `sr09_shop` | por 3 horas | 2,40% |
| MK 14 EBR | `sr13_shop` | por 3 horas | 2,40% |
| H&K UMP | `smg17_shop` | por 3 horas | 2,40% |
| ACR CQB | `smg25_shop` | por 3 horas | 2,40% |
| Mossberg 500 C | `shg08_shop` | por 3 horas | 2,40% |
| Crye Precision SIX12 | `shg32_shop` | por 3 horas | 2,40% |
| Type 97 | `ar16_shop` | por 3 horas | 2,40% |
| ACR | `ar20_shop` | por 3 horas | 2,40% |
| McMillan CS5 | `sr09_shop` | por 1 dia | 0,96% |
| MK 14 EBR | `sr13_shop` | por 1 dia | 0,48% |
| H&K UMP | `smg17_shop` | por 1 dia | 0,48% |
| ACR CQB | `smg25_shop` | por 1 dia | 0,48% |
| Mossberg 500 C | `shg08_shop` | por 1 dia | 0,48% |
| Crye Precision SIX12 | `shg32_shop` | por 1 dia | 0,48% |
| Type 97 | `ar16_shop` | por 1 dia | 0,48% |
| ACR | `ar20_shop` | por 1 dia | 0,48% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Sapper shovel de Inverno | `kn05_camo02` | por 1 hora | 28,2% |
| Sapper shovel de Inverno | `kn05_camo02` | por 5 horas | 26,8% |
| Sapper shovel de Inverno | `kn05_camo02` | por 1 dia | 21,1% |
| KA-BAR Kukri Machete | `kn07` | por 1 dia | 14,1% |
| Katana | `kn13` | por 3 horas | 7,04% |
| Katana | `kn13` | por 1 dia | 2,82% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Moeda "Crown" | `crown_money_item_01` | 50 unidades | 37,0% |
| Moeda "Crown" | `crown_money_item_01` | 75 unidades | 25,0% |
| Moeda "Crown" | `crown_money_item_01` | 100 unidades | 12,5% |
| Moeda "Crown" | `crown_money_item_01` | 125 unidades | 10,0% |
| Moeda "Crown" | `crown_money_item_01` | 150 unidades | 7,50% |
| Moeda "Crown" | `crown_money_item_01` | 175 unidades | 5,00% |
| Moeda "Crown" | `crown_money_item_01` | 200 unidades | 3,00% |

</details>

<details>
<summary><b>Recompensa Especial da Missão Ponta de Lança</b> (<code>random_box_vc_02</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| AUG A3 9mm XS de Inverno | `smg11_camo02_shop` | por 1 dia | 9,62% |
| MC 255 12 de Inverno | `shg10_camo02_shop` | por 1 dia | 9,62% |
| CALICO M9551 de Inverno | `ar07_camo02_shop` | por 1 dia | 9,62% |
| CheyTac M200 de Inverno | `sr08_camo02_shop` | por 1 dia | 9,13% |
| McMillan CS5 | `sr09_shop` | por 1 hora | 4,81% |
| MK 14 EBR | `sr13_shop` | por 1 hora | 4,81% |
| H&K UMP | `smg17_shop` | por 1 hora | 4,81% |
| ACR CQB | `smg25_shop` | por 1 hora | 4,81% |
| Mossberg 500 C | `shg08_shop` | por 1 hora | 4,81% |
| Crye Precision SIX12 | `shg32_shop` | por 1 hora | 4,81% |
| Type 97 | `ar16_shop` | por 1 hora | 4,81% |
| ACR | `ar20_shop` | por 1 hora | 4,81% |
| McMillan CS5 | `sr09_shop` | por 3 horas | 2,40% |
| MK 14 EBR | `sr13_shop` | por 3 horas | 2,40% |
| H&K UMP | `smg17_shop` | por 3 horas | 2,40% |
| ACR CQB | `smg25_shop` | por 3 horas | 2,40% |
| Mossberg 500 C | `shg08_shop` | por 3 horas | 2,40% |
| Crye Precision SIX12 | `shg32_shop` | por 3 horas | 2,40% |
| Type 97 | `ar16_shop` | por 3 horas | 2,40% |
| ACR | `ar20_shop` | por 3 horas | 2,40% |
| McMillan CS5 | `sr09_shop` | por 1 dia | 0,96% |
| MK 14 EBR | `sr13_shop` | por 1 dia | 0,48% |
| H&K UMP | `smg17_shop` | por 1 dia | 0,48% |
| ACR CQB | `smg25_shop` | por 1 dia | 0,48% |
| Mossberg 500 C | `shg08_shop` | por 1 dia | 0,48% |
| Crye Precision SIX12 | `shg32_shop` | por 1 dia | 0,48% |
| Type 97 | `ar16_shop` | por 1 dia | 0,48% |
| ACR | `ar20_shop` | por 1 dia | 0,48% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Sapper shovel de Inverno | `kn05_camo02` | por 1 hora | 28,2% |
| Sapper shovel de Inverno | `kn05_camo02` | por 5 horas | 26,8% |
| Sapper shovel de Inverno | `kn05_camo02` | por 1 dia | 21,1% |
| KA-BAR Kukri Machete | `kn07` | por 1 dia | 14,1% |
| Katana | `kn13` | por 3 horas | 7,04% |
| Katana | `kn13` | por 1 dia | 2,82% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Moeda "Crown" | `crown_money_item_01` | 50 unidades | 37,0% |
| Moeda "Crown" | `crown_money_item_01` | 75 unidades | 25,0% |
| Moeda "Crown" | `crown_money_item_01` | 100 unidades | 12,5% |
| Moeda "Crown" | `crown_money_item_01` | 125 unidades | 10,0% |
| Moeda "Crown" | `crown_money_item_01` | 150 unidades | 7,50% |
| Moeda "Crown" | `crown_money_item_01` | 175 unidades | 5,00% |
| Moeda "Crown" | `crown_money_item_01` | 200 unidades | 3,00% |

</details>

<details>
<summary><b>Recompensa Especial da Missão Ponta de Lança</b> (<code>random_box_vc_03</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| AUG A3 9mm XS de Inverno | `smg11_camo02_shop` | por 1 dia | 9,62% |
| MC 255 12 de Inverno | `shg10_camo02_shop` | por 1 dia | 9,62% |
| CALICO M9551 de Inverno | `ar07_camo02_shop` | por 1 dia | 9,62% |
| CheyTac M200 de Inverno | `sr08_camo02_shop` | por 1 dia | 9,13% |
| McMillan CS5 | `sr09_shop` | por 1 hora | 4,81% |
| MK 14 EBR | `sr13_shop` | por 1 hora | 4,81% |
| H&K UMP | `smg17_shop` | por 1 hora | 4,81% |
| ACR CQB | `smg25_shop` | por 1 hora | 4,81% |
| Mossberg 500 C | `shg08_shop` | por 1 hora | 4,81% |
| Crye Precision SIX12 | `shg32_shop` | por 1 hora | 4,81% |
| Type 97 | `ar16_shop` | por 1 hora | 4,81% |
| ACR | `ar20_shop` | por 1 hora | 4,81% |
| McMillan CS5 | `sr09_shop` | por 3 horas | 2,40% |
| MK 14 EBR | `sr13_shop` | por 3 horas | 2,40% |
| H&K UMP | `smg17_shop` | por 3 horas | 2,40% |
| ACR CQB | `smg25_shop` | por 3 horas | 2,40% |
| Mossberg 500 C | `shg08_shop` | por 3 horas | 2,40% |
| Crye Precision SIX12 | `shg32_shop` | por 3 horas | 2,40% |
| Type 97 | `ar16_shop` | por 3 horas | 2,40% |
| ACR | `ar20_shop` | por 3 horas | 2,40% |
| McMillan CS5 | `sr09_shop` | por 1 dia | 0,96% |
| MK 14 EBR | `sr13_shop` | por 1 dia | 0,48% |
| H&K UMP | `smg17_shop` | por 1 dia | 0,48% |
| ACR CQB | `smg25_shop` | por 1 dia | 0,48% |
| Mossberg 500 C | `shg08_shop` | por 1 dia | 0,48% |
| Crye Precision SIX12 | `shg32_shop` | por 1 dia | 0,48% |
| Type 97 | `ar16_shop` | por 1 dia | 0,48% |
| ACR | `ar20_shop` | por 1 dia | 0,48% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Sapper shovel de Inverno | `kn05_camo02` | por 1 hora | 28,2% |
| Sapper shovel de Inverno | `kn05_camo02` | por 5 horas | 26,8% |
| Sapper shovel de Inverno | `kn05_camo02` | por 1 dia | 21,1% |
| KA-BAR Kukri Machete | `kn07` | por 1 dia | 14,1% |
| Katana | `kn13` | por 3 horas | 7,04% |
| Katana | `kn13` | por 1 dia | 2,82% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Moeda "Crown" | `crown_money_item_01` | 50 unidades | 37,0% |
| Moeda "Crown" | `crown_money_item_01` | 75 unidades | 25,0% |
| Moeda "Crown" | `crown_money_item_01` | 100 unidades | 12,5% |
| Moeda "Crown" | `crown_money_item_01` | 125 unidades | 10,0% |
| Moeda "Crown" | `crown_money_item_01` | 150 unidades | 7,50% |
| Moeda "Crown" | `crown_money_item_01` | 175 unidades | 5,00% |
| Moeda "Crown" | `crown_money_item_01` | 200 unidades | 3,00% |

</details>

<details>
<summary><b>Recompensa Especial da Missão Zênite.</b> (<code>random_box_rw_03</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| AUG A3 H_bar de Inverno | `mg08_camo02_shop` | por 1 dia | 9,62% |
| XM8 Sharpshooter de Inverno | `sr05_camo02_shop` | por 1 dia | 9,62% |
| FN P90 de Inverno | `smg09_camo02_shop` | por 1 dia | 9,62% |
| Benelli Nova tactical de Inverno | `shg15_camo02_shop` | por 1 dia | 9,13% |
| McMillan CS5 | `sr09_shop` | por 1 hora | 4,81% |
| MK 14 EBR | `sr13_shop` | por 1 hora | 4,81% |
| H&K UMP | `smg17_shop` | por 1 hora | 4,81% |
| ACR CQB | `smg25_shop` | por 1 hora | 4,81% |
| Mossberg 500 C | `shg08_shop` | por 1 hora | 4,81% |
| Crye Precision SIX12 | `shg32_shop` | por 1 hora | 4,81% |
| Type 97 | `ar16_shop` | por 1 hora | 4,81% |
| ACR | `ar20_shop` | por 1 hora | 4,81% |
| McMillan CS5 | `sr09_shop` | por 3 horas | 2,40% |
| MK 14 EBR | `sr13_shop` | por 3 horas | 2,40% |
| H&K UMP | `smg17_shop` | por 3 horas | 2,40% |
| ACR CQB | `smg25_shop` | por 3 horas | 2,40% |
| Mossberg 500 C | `shg08_shop` | por 3 horas | 2,40% |
| Crye Precision SIX12 | `shg32_shop` | por 3 horas | 2,40% |
| Type 97 | `ar16_shop` | por 3 horas | 2,40% |
| ACR | `ar20_shop` | por 3 horas | 2,40% |
| McMillan CS5 | `sr09_shop` | por 1 dia | 0,96% |
| MK 14 EBR | `sr13_shop` | por 1 dia | 0,48% |
| H&K UMP | `smg17_shop` | por 1 dia | 0,48% |
| ACR CQB | `smg25_shop` | por 1 dia | 0,48% |
| Mossberg 500 C | `shg08_shop` | por 1 dia | 0,48% |
| Crye Precision SIX12 | `shg32_shop` | por 1 dia | 0,48% |
| Type 97 | `ar16_shop` | por 1 dia | 0,48% |
| ACR | `ar20_shop` | por 1 dia | 0,48% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| H&K USP de Inverno | `pt03_camo02_shop` | por 1 dia | 37,9% |
| Steyr M9A1 de Inverno | `pt06_camo02_shop` | por 1 dia | 36,4% |
| M1911A1 | `pt16_shop` | por 1 dia | 7,58% |
| Mateba Autorevolver | `pt26_shop` | por 1 dia | 7,58% |
| H&K USP | `pt03_shop` | por 1 dia | 7,58% |
| Glock 18C | `pt21_shop` | por 1 dia | 3,03% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Moeda "Crown" | `crown_money_item_01` | 50 unidades | 37,0% |
| Moeda "Crown" | `crown_money_item_01` | 75 unidades | 25,0% |
| Moeda "Crown" | `crown_money_item_01` | 100 unidades | 12,5% |
| Moeda "Crown" | `crown_money_item_01` | 125 unidades | 10,0% |
| Moeda "Crown" | `crown_money_item_01` | 150 unidades | 7,50% |
| Moeda "Crown" | `crown_money_item_01` | 175 unidades | 5,00% |
| Moeda "Crown" | `crown_money_item_01` | 200 unidades | 3,00% |

</details>

<details>
<summary><b>SILVER CASE</b> (<code>warcase_zsd01_free_silver_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M1911A1 | `pt16_shop` | por 2 dias | 27,5% |
| S&W Survival Tanto Blade | `kn10` | por 2 dias | 25,0% |
| Hawk Pump City | `shg12_camo04_shop` | por 2 dias | 25,0% |
| AK-103 City | `ar04_camo04_shop` | por 2 dias | 22,5% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Calçados Anticlaymore | `engineer_shoes_01` | por 12 horas | 27,5% |
| Galochas | `medic_shoes_02` | por 12 horas | 25,0% |
| Calçados de Sapador | `sniper_shoes_01` | por 12 horas | 25,0% |
| Calçados de Espião | `shared_shoes_07` | por 12 horas | 22,5% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 50 unidades | 55,0% |
| MOEDA "GP" | `game_money_item_01` | 200 unidades | 14,7% |
| MOEDA "GP" | `game_money_item_01` | 650 unidades | 9,19% |
| MOEDA "GP" | `game_money_item_01` | 1.000 unidades | 9,19% |
| Granada de Nocaute | `explosivegrenade02_c` | 1 unidade | 3,68% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 2,76% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 1,84% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 0,92% |
| Moeda "Crown" | `crown_money_item_01` | 5 unidades | 0,92% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 0,92% |
| Moeda "Crown" | `crown_money_item_01` | 15 unidades | 0,55% |
| Moeda "Crown" | `crown_money_item_01` | 30 unidades | 0,37% |

</details>

<details>
<summary><b>Warbox AS50</b> (<code>random_box_04</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Sniper Esquadrão "Paragon" | `sniper_fbs_usf_01` | por 1 dia | 17,5% |
| C.S.F. Sniper | `sniper_fbs_cf_01` | por 1 dia | 17,5% |
| Traje de Resistência de Sniper | `sniper_fbs_23fb_01` | por 1 dia | 17,5% |
| Barrett M107 | `sr15_shop` | por 1 dia | 17,5% |
| Barrett M107 | `sr15_shop` | por 3 dias | 9,71% |
| AS50 | `sr04_shop` | por 3 horas | 7,77% |
| AS50 | `sr04_shop` | por 1 hora | 7,77% |
| AS50 | `sr04_shop` | por 1 dia | 2,91% |
| AS50 | `sr04_shop` | definitivo | 1,94% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox de Bônus Diário</b> (<code>random_box_daily_02</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Mina Terrestre | `claymoreexplosive04_c` | 5 unidades | 1,82% |
| Granada de Fumaça IV | `smokegrenade04_c` | 5 unidades | 1,82% |
| M84 | `flashbang` | por 3 dias | 1,82% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 1,82% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 1,82% |
| M84 | `flashbang` | por 2 dias | 1,82% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 1,82% |
| Granada de Fumaça IV | `smokegrenade04_c` | 2 unidades | 1,82% |
| M84 | `flashbang` | por 1 dia | 1,69% |
| Colete "Titan-II" | `shared_vest_07` | por 1 dia | 1,56% |
| Colete de Assalto | `shared_vest_09` | por 1 dia | 1,56% |
| Colete "Arma" | `shared_vest_02` | por 1 dia | 1,56% |
| Luvas de Kevlar | `shared_hands_05` | por 1 dia | 1,56% |
| Calçados Leves | `shared_shoes_05` | por 1 dia | 1,56% |
| Calçados anticlaymore | `soldier_shoes_02` | por 1 dia | 1,56% |
| Calçados Deslizantes | `shared_shoes_08` | por 1 dia | 1,56% |
| CheyTac M200 | `sr08_shop` | por 1 dia | 1,56% |
| Beretta MX4 Storm | `smg26_shop` | por 1 dia | 1,56% |
| UTAS UTS-15 | `shg26_shop` | por 1 dia | 1,56% |
| Famas F1 | `ar13_shop` | por 1 dia | 1,56% |
| Mateba Autorevolver | `pt26_shop` | por 1 dia | 1,56% |
| KA-BAR Utility Knife | `kn06` | por 1 dia | 1,56% |
| Barrett M98B | `sr16_shop` | por 1 dia | 1,56% |
| SIG 552 | `smg23_shop` | por 1 dia | 1,56% |
| Kel-Tec Shotgun | `shg13_shop` | por 1 dia | 1,56% |
| AUG A3 H_bar | `mg08_shop` | por 1 dia | 1,56% |
| H&K USP | `pt03_shop` | por 1 dia | 1,56% |
| Army Knife | `kn04` | por 1 dia | 1,56% |
| M16 SPR Custom | `sr23_shop` | por 1 dia | 1,56% |
| M4 CQB | `smg13_shop` | por 1 dia | 1,56% |
| SPAS-12 | `shg06_shop` | por 1 dia | 1,56% |
| Daewoo K3 | `mg03_shop` | por 1 dia | 1,56% |
| Colete "Titan-II" | `shared_vest_07` | por 2 dias | 1,30% |
| Colete de Assalto | `shared_vest_09` | por 2 dias | 1,30% |
| Colete "Arma" | `shared_vest_02` | por 2 dias | 1,30% |
| Luvas de Kevlar | `shared_hands_05` | por 2 dias | 1,30% |
| Calçados Leves | `shared_shoes_05` | por 2 dias | 1,30% |
| Calçados anticlaymore | `soldier_shoes_02` | por 2 dias | 1,30% |
| Calçados Deslizantes | `shared_shoes_08` | por 2 dias | 1,30% |
| CheyTac M200 | `sr08_shop` | por 2 dias | 1,30% |
| Beretta MX4 Storm | `smg26_shop` | por 2 dias | 1,30% |
| UTAS UTS-15 | `shg26_shop` | por 2 dias | 1,30% |
| Famas F1 | `ar13_shop` | por 2 dias | 1,30% |
| Mateba Autorevolver | `pt26_shop` | por 2 dias | 1,30% |
| KA-BAR Utility Knife | `kn06` | por 2 dias | 1,30% |
| Barrett M98B | `sr16_shop` | por 2 dias | 1,30% |
| SIG 552 | `smg23_shop` | por 2 dias | 1,30% |
| Kel-Tec Shotgun | `shg13_shop` | por 2 dias | 1,30% |
| AUG A3 H_bar | `mg08_shop` | por 2 dias | 1,30% |
| H&K USP | `pt03_shop` | por 2 dias | 1,30% |
| Army Knife | `kn04` | por 2 dias | 1,30% |
| M16 SPR Custom | `sr23_shop` | por 2 dias | 1,30% |
| M4 CQB | `smg13_shop` | por 2 dias | 1,30% |
| SPAS-12 | `shg06_shop` | por 2 dias | 1,30% |
| Daewoo K3 | `mg03_shop` | por 2 dias | 1,30% |
| Colete de Assalto | `shared_vest_09` | por 7 dias | 0,91% |
| Colete "Titan-II" | `shared_vest_07` | por 7 dias | 0,91% |
| Colete "Arma" | `shared_vest_02` | por 7 dias | 0,78% |
| Luvas de Kevlar | `shared_hands_05` | por 7 dias | 0,78% |
| Calçados Leves | `shared_shoes_05` | por 7 dias | 0,78% |
| Calçados anticlaymore | `soldier_shoes_02` | por 7 dias | 0,78% |
| Calçados Deslizantes | `shared_shoes_08` | por 7 dias | 0,78% |
| CheyTac M200 | `sr08_shop` | por 7 dias | 0,78% |
| Beretta MX4 Storm | `smg26_shop` | por 7 dias | 0,78% |
| UTAS UTS-15 | `shg26_shop` | por 7 dias | 0,78% |
| Famas F1 | `ar13_shop` | por 7 dias | 0,78% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 0,78% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 0,78% |
| Barrett M98B | `sr16_shop` | por 7 dias | 0,78% |
| SIG 552 | `smg23_shop` | por 7 dias | 0,78% |
| Kel-Tec Shotgun | `shg13_shop` | por 7 dias | 0,78% |
| AUG A3 H_bar | `mg08_shop` | por 7 dias | 0,78% |
| H&K USP | `pt03_shop` | por 7 dias | 0,78% |
| Army Knife | `kn04` | por 7 dias | 0,78% |
| M16 SPR Custom | `sr23_shop` | por 7 dias | 0,78% |
| M4 CQB | `smg13_shop` | por 7 dias | 0,78% |
| SPAS-12 | `shg06_shop` | por 7 dias | 0,78% |
| Daewoo K3 | `mg03_shop` | por 7 dias | 0,78% |

</details>

<details>
<summary><b>Warbox de Crown</b> (<code>random_box_daily_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Colete Crown | `shared_vest_crown_02` | por 3 dias | 22,2% |
| Luvas Crown | `shared_hands_crown_02` | por 3 dias | 11,1% |
| Calçados Crown | `shared_shoes_crown_02` | por 3 dias | 11,1% |
| Colete Crown | `shared_vest_crown_02` | por 2 dias | 11,1% |
| Luvas Crown | `shared_hands_crown_02` | por 2 dias | 11,1% |
| Calçados Crown | `shared_shoes_crown_02` | por 2 dias | 11,1% |
| Colete Crown | `shared_vest_crown_02` | por 1 dia | 11,1% |
| Luvas Crown | `shared_hands_crown_02` | por 1 dia | 11,1% |
| Calçados Crown | `shared_shoes_crown_02` | por 1 dia | 0,000% |

</details>

<details>
<summary><b>Warbox de Halloween</b> (<code>random_box_hlw_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Colete de Halloween Ver.2 | `shared_vest_hlw_02` | por 7 dias | 10,0% |
| Capacete de Halloween | `shared_helmet_hlw_01` | por 7 dias | 10,0% |
| Capacete de Halloween Ver.2 | `shared_helmet_hlw_02` | por 7 dias | 10,0% |
| Máscara Dread | `shared_helmet_hlw_03` | por 7 dias | 10,0% |
| Colete de Halloween Ver.2 | `shared_vest_hlw_02` | por 5 dias | 10,0% |
| Capacete de Halloween | `shared_helmet_hlw_01` | por 5 dias | 10,0% |
| Capacete de Halloween Ver.2 | `shared_helmet_hlw_02` | por 5 dias | 10,0% |
| Máscara Dread | `shared_helmet_hlw_03` | por 5 dias | 9,00% |
| Colete de Halloween Ver.2 | `shared_vest_hlw_02` | por 14 dias | 6,00% |
| Capacete de Halloween | `shared_helmet_hlw_01` | por 14 dias | 5,00% |
| Capacete de Halloween Ver.2 | `shared_helmet_hlw_02` | por 14 dias | 5,00% |
| Máscara Dread | `shared_helmet_hlw_03` | por 14 dias | 5,00% |

</details>

<details>
<summary><b>Warbox de Halloween</b> (<code>random_box_hlw_02</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Dreadful Cleaver | `kn15_hlw01` | por 7 dias | 13,3% |
| Katana Anti-Ciborgue | `kn13_zsd01` | por 7 dias | 13,3% |
| Army Knife Anti-Ciborgue | `kn04_hlw01` | por 7 dias | 13,3% |
| Dreadful Cleaver | `kn15_hlw01` | por 5 dias | 13,3% |
| Katana Anti-Ciborgue | `kn13_zsd01` | por 5 dias | 13,3% |
| Army Knife Anti-Ciborgue | `kn04_hlw01` | por 5 dias | 12,0% |
| Dreadful Cleaver | `kn15_hlw01` | por 14 dias | 8,00% |
| Katana Anti-Ciborgue | `kn13_zsd01` | por 14 dias | 6,67% |
| Army Knife Anti-Ciborgue | `kn04_hlw01` | por 14 dias | 6,67% |

</details>

<details>
<summary><b>Warbox de Teste (ITEM COM EXPIRAÇÃO)</b> (<code>random_box_test_02</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| AUG A3 | `ar03_shop` | por 3 dias | 95,2% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 2,41% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 2,41% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Army Knife | `kn04` | por 7 dias | 34,6% |
| Granada de Fumaça II | `smokegrenade02` | por 7 dias | 34,6% |
| XM8 | `ar05_shop` | por 3 dias | 30,8% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 100 unidades | 69,5% |
| MOEDA "GP" | `game_money_item_01` | 400 unidades | 18,6% |
| MOEDA "GP" | `game_money_item_01` | 750 unidades | 11,9% |

</details>

<details>
<summary><b>Warbox de Teste (ITEM CONSUMÍVEL)</b> (<code>random_box_test_03</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 95,7% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 2,15% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 2,15% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça II | `smokegrenade02` | por 3 dias | 41,3% |
| Army Knife | `kn04` | por 3 dias | 34,8% |
| H&K USP | `pt03_shop` | por 7 dias | 23,9% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 100 unidades | 93,4% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 4,69% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 1,88% |

</details>

<details>
<summary><b>Warbox de Teste (ITEM DURÁVEL)</b> (<code>random_box_test_04</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Tavor TAR-21 | `ar01_shop` | definitivo | 95,2% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 2,41% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 2,41% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Army Knife | `kn04` | por 3 dias | 44,1% |
| H&K USP | `pt03_shop` | por 7 dias | 29,4% |
| XM8 | `ar05_shop` | por 3 dias | 26,5% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 1.000 unidades | 70,0% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 21,4% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 8,57% |

</details>

<details>
<summary><b>Warbox de Teste (ITEM PERMANENTE)</b> (<code>random_box_test_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| FN F2000 | `ar10_shop` | definitivo | 92,9% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,53% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 3,53% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 50,0% |
| H&K USP | `pt03_shop` | por 7 dias | 26,3% |
| XM8 | `ar05_shop` | por 3 dias | 23,7% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 100 unidades | 93,4% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 4,69% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 1,88% |

</details>

<details>
<summary><b>Warbox de Teste (RECOMPENSA GARANTIDA)</b> (<code>random_box_test_05</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 89,2% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 9,01% |
| Tavor TAR-21 | `ar01_shop` | definitivo | 1,80%, garantido na caixa 8 |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Army Knife | `kn04` | por 3 dias | 44,1% |
| H&K USP | `pt03_shop` | por 7 dias | 29,4% |
| XM8 | `ar05_shop` | por 3 dias | 26,5% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 1.000 unidades | 70,0% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 21,4% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 8,57% |

</details>

<details>
<summary><b>Warbox de Teste (RECOMPENSA GARANTIDA)</b> (<code>random_box_test_06</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 46,7% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 33,3% |
| Tavor TAR-21 | `ar01_shop` | definitivo | 20,0%, garantido na caixa 6 |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Army Knife | `kn04` | por 3 dias | 44,1% |
| H&K USP | `pt03_shop` | por 7 dias | 29,4% |
| XM8 | `ar05_shop` | por 3 dias | 26,5% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 1.000 unidades | 70,0% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 21,4% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 8,57% |

</details>

<details>
<summary><b>Warbox de Teste (RESTRIÇÃO DE PATENTE)</b> (<code>random_box_test_08</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| FN F2000 | `ar10_shop` | definitivo | 92,9% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,53% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 3,53% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 50,0% |
| H&K USP | `pt03_shop` | por 7 dias | 26,3% |
| XM8 | `ar05_shop` | por 3 dias | 23,7% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 100 unidades | 93,4% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 4,69% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 1,88% |

</details>

<details>
<summary><b>Warbox FN SCAR</b> (<code>random_box_02</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Fuzileiro Esquadrão "Paragon" | `soldier_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Fuzileiro | `soldier_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Fuzileiro | `soldier_fbs_23fb_01` | por 1 dia | 18,0% |
| SIG 551 | `ar08_shop` | por 1 dia | 18,0% |
| SIG 551 | `ar08_shop` | por 3 dias | 10,0% |
| FN SCAR-H | `ar11_shop` | por 1 hora | 8,00% |
| FN SCAR-H | `ar11_shop` | por 3 horas | 5,00% |
| FN SCAR-H | `ar11_shop` | por 1 dia | 3,00% |
| FN SCAR-H | `ar11_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox Gold</b> (<code>random_box_daily_03</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 1,82% |
| Colete "Titan-II" | `shared_vest_07` | por 1 dia | 1,82% |
| Colete de Assalto | `shared_vest_09` | por 1 dia | 1,82% |
| Colete "Arma" | `shared_vest_02` | por 1 dia | 1,82% |
| Luvas de Kevlar | `shared_hands_05` | por 1 dia | 1,82% |
| Calçados Leves | `shared_shoes_05` | por 1 dia | 1,82% |
| Calçados anticlaymore | `soldier_shoes_02` | por 1 dia | 1,82% |
| Calçados Deslizantes | `shared_shoes_08` | por 1 dia | 1,82% |
| CheyTac M200 | `sr08_shop` | por 1 dia | 1,82% |
| Beretta MX4 Storm | `smg26_shop` | por 1 dia | 1,82% |
| UTAS UTS-15 | `shg26_shop` | por 1 dia | 1,82% |
| Famas F1 | `ar13_shop` | por 1 dia | 1,82% |
| Barrett M98B | `sr16_shop` | por 1 dia | 1,82% |
| SIG 552 | `smg23_shop` | por 1 dia | 1,82% |
| Kel-Tec Shotgun | `shg13_shop` | por 1 dia | 1,82% |
| Mina Terrestre | `claymoreexplosive04_c` | 5 unidades | 1,70% |
| Granada de Fumaça IV | `smokegrenade04_c` | 5 unidades | 1,70% |
| M84 | `flashbang` | por 7 dias | 1,70% |
| Colete "Arma" | `shared_vest_02` | por 7 dias | 1,70% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 1,70% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 1,70% |
| M84 | `flashbang` | por 2 dias | 1,70% |
| Colete "Arma" | `shared_vest_02` | por 2 dias | 1,70% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 1,70% |
| Granada de Fumaça IV | `smokegrenade04_c` | 2 unidades | 1,70% |
| AUG A3 H_bar | `mg08_shop` | por 1 dia | 1,70% |
| Colete "Titan-II" | `shared_vest_07` | por 2 dias | 1,58% |
| Colete de Assalto | `shared_vest_09` | por 2 dias | 1,58% |
| Luvas de Kevlar | `shared_hands_05` | por 2 dias | 1,58% |
| Calçados Leves | `shared_shoes_05` | por 2 dias | 1,58% |
| Calçados anticlaymore | `soldier_shoes_02` | por 2 dias | 1,58% |
| Calçados Deslizantes | `shared_shoes_08` | por 2 dias | 1,58% |
| CheyTac M200 | `sr08_shop` | por 2 dias | 1,58% |
| Beretta MX4 Storm | `smg26_shop` | por 2 dias | 1,58% |
| UTAS UTS-15 | `shg26_shop` | por 2 dias | 1,58% |
| Famas F1 | `ar13_shop` | por 2 dias | 1,58% |
| Barrett M98B | `sr16_shop` | por 2 dias | 1,58% |
| SIG 552 | `smg23_shop` | por 2 dias | 1,58% |
| Kel-Tec Shotgun | `shg13_shop` | por 2 dias | 1,58% |
| AUG A3 H_bar | `mg08_shop` | por 2 dias | 1,58% |
| Colete "Titan-II" | `shared_vest_07` | por 7 dias | 1,46% |
| Colete de Assalto | `shared_vest_09` | por 7 dias | 1,46% |
| Luvas de Kevlar | `shared_hands_05` | por 7 dias | 1,46% |
| Calçados Leves | `shared_shoes_05` | por 7 dias | 1,46% |
| Calçados anticlaymore | `soldier_shoes_02` | por 7 dias | 1,46% |
| Calçados Deslizantes | `shared_shoes_08` | por 7 dias | 1,46% |
| CheyTac M200 | `sr08_shop` | por 7 dias | 1,46% |
| Beretta MX4 Storm | `smg26_shop` | por 7 dias | 1,46% |
| UTAS UTS-15 | `shg26_shop` | por 7 dias | 1,46% |
| Famas F1 | `ar13_shop` | por 7 dias | 1,46% |
| Barrett M98B | `sr16_shop` | por 7 dias | 1,46% |
| SIG 552 | `smg23_shop` | por 7 dias | 1,46% |
| Kel-Tec Shotgun | `shg13_shop` | por 7 dias | 1,46% |
| AUG A3 H_bar | `mg08_shop` | por 7 dias | 1,46% |
| AS50 Crown | `sr04_crown02_shop` | por 1 dia | 0,97% |
| Kriss super V Crown | `smg03_crown02_shop` | por 1 dia | 0,97% |
| Mossberg 500 Custom Crown | `shg08_crown02_shop` | por 1 dia | 0,97% |
| FN SCAR-H Crown | `ar11_crown02_shop` | por 1 dia | 0,97% |
| AS50 Crown | `sr04_crown02_shop` | por 2 dias | 0,85% |
| Kriss super V Crown | `smg03_crown02_shop` | por 2 dias | 0,85% |
| Mossberg 500 Custom Crown | `shg08_crown02_shop` | por 2 dias | 0,85% |
| FN SCAR-H Crown | `ar11_crown02_shop` | por 2 dias | 0,85% |
| AS50 Crown | `sr04_crown02_shop` | por 7 dias | 0,73% |
| Kriss super V Crown | `smg03_crown02_shop` | por 7 dias | 0,73% |
| Mossberg 500 Custom Crown | `shg08_crown02_shop` | por 7 dias | 0,73% |
| FN SCAR-H Crown | `ar11_crown02_shop` | por 7 dias | 0,73% |
| VSS Vintorez | `sr01_shop` | definitivo | 0,24% |
| Calico M960A | `smg05_shop` | definitivo | 0,12% |
| Anakon Semi-Auto shotgun | `shg30_shop` | definitivo | 0,12% |
| FN F2000 | `ar10_shop` | definitivo | 0,12% |
| Barrett M107 | `sr15_shop` | definitivo | 0,12% |
| JS 9mm | `smg30_shop` | definitivo | 0,12% |
| Jackhammer | `shg02_shop` | definitivo | 0,12% |
| AUG A3 | `ar03_shop` | definitivo | 0,12% |

</details>

<details>
<summary><b>Warbox M951S</b> (<code>random_box_07</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Sniper Esquadrão "Paragon" | `sniper_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Sniper | `sniper_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Sniper | `sniper_fbs_23fb_01` | por 1 dia | 18,0% |
| Barrett M107 | `sr15_shop` | por 1 dia | 18,0% |
| Barrett M107 | `sr15_shop` | por 3 dias | 10,0% |
| Calico M951S | `sr07_shop` | por 1 hora | 8,00% |
| Calico M951S | `sr07_shop` | por 3 horas | 5,00% |
| Calico M951S | `sr07_shop` | por 1 dia | 3,00% |
| Calico M951S | `sr07_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox Machado Tático</b> (<code>random_box_37</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| KA-BAR Utility Knife | `kn06` | por 1 dia | 38,9% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 25,0% |
| Machado Tático | `kn16` | por 1 hora | 20,0% |
| Machado Tático | `kn16` | por 3 horas | 9,99% |
| Machado Tático | `kn16` | por 1 dia | 5,00% |
| Machado Tático | `kn16` | definitivo | 1,00% |
| Machado Tático Gold | `kn16_gold01` | definitivo | 0,20%, garantido na caixa 1000 |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 26,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 17,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 17,4% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 13,0% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 8,78% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 8,70% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 8,70% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 70,9% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 21,7% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 4,35% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,04% |

</details>

<details>
<summary><b>Warbox Saiga Bullpup</b> (<code>random_box_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Médico Esquadrão "Paragon" | `medic_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Médico | `medic_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Médico | `medic_fbs_23fb_01` | por 1 dia | 18,0% |
| Cobray Striker | `shg11_shop` | por 1 dia | 18,0% |
| Cobray Striker | `shg11_shop` | por 3 dias | 10,0% |
| Saiga Bullpup | `shg07_shop` | por 1 hora | 8,00% |
| Saiga Bullpup | `shg07_shop` | por 3 horas | 5,00% |
| Saiga Bullpup | `shg07_shop` | por 1 dia | 3,00% |
| Saiga Bullpup | `shg07_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 76,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 14,4% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 4,81% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 4,81% |

</details>

<details>
<summary><b>Warbox Tavor SMG</b> (<code>random_box_03</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Engenheiro Esquadrão "Paragon" | `engineer_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Engenheiro | `engineer_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Engenheiro | `engineer_fbs_23fb_01` | por 1 dia | 18,0% |
| JS 9mm | `smg30_shop` | por 1 dia | 18,0% |
| JS 9mm | `smg30_shop` | por 3 dias | 10,0% |
| Tavor CTAR-21 | `smg10_shop` | por 1 hora | 8,00% |
| Tavor CTAR-21 | `smg10_shop` | por 3 horas | 5,00% |
| Tavor CTAR-21 | `smg10_shop` | por 1 dia | 3,00% |
| Tavor CTAR-21 | `smg10_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox Teste (ITEM NORMAL)</b> (<code>random_box_test_07</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 46,7% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 33,3% |
| Tavor TAR-21 | `ar01_shop` | definitivo | 20,0%, garantido na caixa 6 |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Army Knife | `kn04` | por 3 dias | 44,1% |
| H&K USP | `pt03_shop` | por 7 dias | 29,4% |
| XM8 | `ar05_shop` | por 3 dias | 26,5% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Traje Especial do Médico | `medic_fbs_01_test` | definitivo | 80,9% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 13,6% |
| MOEDA "GP" | `game_money_item_01` | 10.000 unidades | 5,45% |

</details>

<details>
<summary><b>Warbox USAS-12</b> (<code>random_box_06</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Médico Esquadrão "Paragon" | `medic_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Médico | `medic_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Médico | `medic_fbs_23fb_01` | por 1 dia | 18,0% |
| Cobray Striker | `shg11_shop` | por 1 dia | 18,0% |
| Cobray Striker | `shg11_shop` | por 3 dias | 10,0% |
| USAS-12 | `shg05_shop` | por 1 hora | 8,00% |
| USAS-12 | `shg05_shop` | por 3 horas | 5,00% |
| USAS-12 | `shg05_shop` | por 1 dia | 3,00% |
| USAS-12 | `shg05_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,9% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 14,4% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 14,4% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,5% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,8% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 7,19% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 7,19% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 7,19% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,47% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>Warbox XM8 Compact</b> (<code>random_box_15</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Engenheiro Esquadrão "Paragon" | `engineer_fbs_usf_01` | por 1 dia | 18,0% |
| C.S.F. Engenheiro | `engineer_fbs_cf_01` | por 1 dia | 18,0% |
| Traje de Resistência de Engenheiro | `engineer_fbs_23fb_01` | por 1 dia | 18,0% |
| JS 9mm | `smg30_shop` | por 1 dia | 18,0% |
| JS 9mm | `smg30_shop` | por 3 dias | 10,0% |
| XM8 Compact | `smg08_shop` | por 1 hora | 8,00% |
| XM8 Compact | `smg08_shop` | por 3 horas | 5,00% |
| XM8 Compact | `smg08_shop` | por 1 dia | 3,00% |
| XM8 Compact | `smg08_shop` | definitivo | 2,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 20,1% |
| Granada de Nocaute | `explosivegrenade02_c` | 5 unidades | 13,9% |
| Mateba Autorevolver | `pt26_shop` | por 3 dias | 13,9% |
| KA-BAR Utility Knife | `kn06` | por 3 dias | 11,1% |
| Mina Terrestre | `claymoreexplosive04_c` | 1 unidade | 10,4% |
| Mina Terrestre | `claymoreexplosive04_c` | 2 unidades | 10,4% |
| Granada de Fumaça IV | `smokegrenade04_c` | 7 unidades | 6,94% |
| Mateba Autorevolver | `pt26_shop` | por 7 dias | 6,94% |
| KA-BAR Utility Knife | `kn06` | por 7 dias | 6,25% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 200 unidades | 79,0% |
| Pontos de Experiência | `exp_item_01` | 500 unidades | 15,0% |
| Pontos de Experiência | `exp_item_01` | 1.500 unidades | 3,00% |
| Pontos de Experiência | `exp_item_01` | 1.000 unidades | 3,00% |

</details>

<details>
<summary><b>sem nome nos textos</b> (<code>random_box_25</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Pontos de Experiência | `exp_item_01` | 50 unidades | 79,2% |
| Pontos de Experiência | `exp_item_01` | 125 unidades | 14,9% |
| Pontos de Experiência | `exp_item_01` | 250 unidades | 2,97% |
| Pontos de Experiência | `exp_item_01` | 350 unidades | 1,98% |
| (sem nome) | `pt30_pink01_shop` | definitivo | 1,00% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| M84 | `flashbang` | por 1 dia | 21,1% |
| Granada de Fumaça IV | `smokegrenade04_c` | 1 unidade | 20,0% |
| Granada de Nocaute | `explosivegrenade02_c` | 3 unidades | 15,8% |
| Moeda de ressurreição | `coin_01` | 1 unidade | 11,6% |
| Mina Terrestre | `claymoreexplosive04_c` | 3 unidades | 10,5% |
| M84 | `flashbang` | por 3 dias | 10,5% |
| Granada de Fumaça IV | `smokegrenade04_c` | 3 unidades | 10,5% |

</details>

<details>
<summary><b>sem nome nos textos</b> (<code>random_box_br_01</code>), fora da loja</summary>

<br>

**Grupo 1** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Glock 18C | `pt21_shop` | por 3 horas | 18,2% |
| SIG Sauer P226 C | `pt14_shop` | por 3 horas | 9,09% |
| McMillan CS5 | `sr09_shop` | por 3 horas | 9,09% |
| MK 14 EBR | `sr13_shop` | por 3 horas | 9,09% |
| H&K UMP | `smg17_shop` | por 3 horas | 9,09% |
| ACR CQB | `smg25_shop` | por 3 horas | 9,09% |
| Crye Precision SIX12 | `shg32_shop` | por 3 horas | 9,09% |
| Mossberg 500 C | `shg08_shop` | por 3 horas | 9,09% |
| M249 Para | `mg07_shop` | por 3 horas | 9,09% |
| Type 97 | `ar16_shop` | por 3 horas | 9,09% |
| ACR | `ar20_shop` | por 3 horas | 0,000% |

**Grupo 2** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| Calçados anticlaymore | `soldier_shoes_02` | por 1 dia | 28,6% |
| Calçados Deslizantes | `shared_shoes_08` | por 1 dia | 14,3% |
| Calçados Leves | `shared_shoes_05` | por 1 dia | 14,3% |
| Luvas de Kevlar | `shared_hands_05` | por 1 dia | 14,3% |
| Luvas de Combate | `shared_hands_04` | por 1 dia | 14,3% |
| Colete "Titan-II" | `shared_vest_07` | por 1 dia | 14,3% |
| Colete "Arma" | `shared_vest_02` | por 1 dia | 0,000% |

**Grupo 3** (sai um destes)

| Prêmio | Nome interno | Forma | Chance |
|---|---|---|---|
| MOEDA "GP" | `game_money_item_01` | 100 unidades | 40,0% |
| MOEDA "GP" | `game_money_item_01` | 400 unidades | 20,0% |
| MOEDA "GP" | `game_money_item_01` | 750 unidades | 20,0% |
| MOEDA "GP" | `game_money_item_01` | 1.000 unidades | 20,0% |
| MOEDA "GP" | `game_money_item_01` | 3.000 unidades | 0,000% |

</details>
