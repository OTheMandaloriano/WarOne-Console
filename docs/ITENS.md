# Itens do Level Up Local 3

O que é cada item do jogo e como entregar a um jogador pelo chat. São 1.177 itens que o emulador conhece; 992 têm
nome em português nos textos do jogo. A lista inteira, com todos os campos, está em `itens.csv`.

Este arquivo é gerado por `servidor/ferramentas/gerar_lista_de_itens.py`. Não edite à mão.

## Como entregar um item

```
/remote giveitem apelido item tipo valor
```

| Parte | O que escrever |
|---|---|
| `apelido` | O apelido do jogador, como aparece no jogo. `@online` entrega a todos os conectados e `@all` a todas as contas |
| `item` | O nome interno do item (a segunda coluna das tabelas abaixo) |
| `tipo` e `valor` | A forma da entrega, na tabela a seguir. São sempre quatro partes: quando o valor não conta, escreva `0` |

| Tipo | O jogador recebe | Valor | Exemplo |
|---|---|---|---|
| `d` | O item definitivo, com desgaste: gasta com o uso e conserta na oficina | não conta, escreva `0` | `/remote giveitem Fulano ar01_shop d 0` |
| `e` | O item por um prazo | número e unidade: `12h` horas, `7d` dias, `1m` mês de 28 dias | `/remote giveitem Fulano ar01_shop e 7d` |
| `q` | Uma quantidade de um item que se gasta | a quantidade | `/remote giveitem Fulano coin_01 q 5` |
| `u` | O item definitivo, sem desgaste | não conta, escreva `0` | `/remote giveitem Fulano soldier_fbs_cf_01 u 0` |

- O item chega em até 10 segundos se o jogador estiver conectado, com o aviso de item recebido. Se ele estiver fora,
  fica guardado e chega quando ele entrar.
- Repetir `d` para quem já tem o item soma mais durabilidade ao mesmo item. Repetir `e` soma prazo. Repetir `q`
  soma quantidade. Repetir `u` cria um item repetido no inventário: use uma vez só por jogador.
- O comando só confere se o item existe. Ele não confere se o tipo combina com o item: siga a coluna
  **Entrega sugerida**, que vem de como a loja do jogo vende cada um.
- Para achar um item sem sair do jogo: `/remote item texto` procura pelo nome em português ou pelo nome interno.

## Os mais pedidos

| O que você quer | Comando |
|---|---|
| Desert Eagle Gold, definitiva | `/remote giveitem Fulano pt01_gold01_shop d 0` |
| AX308 Gold, definitiva | `/remote giveitem Fulano sr31_gold01_shop d 0` |
| M249 Para Gold, definitiva | `/remote giveitem Fulano mg07_gold01_shop d 0` |
| Fabarm S.A.T. 8 Pro Gold, definitiva | `/remote giveitem Fulano shg35_gold01_shop d 0` |
| SCAR-L PDW Gold, definitiva | `/remote giveitem Fulano smg31_gold01_shop d 0` |
| Machado Tático Gold, definitiva | `/remote giveitem Fulano kn16_gold01 d 0` |
| 5.000 de experiência | `/remote giveitem Fulano exp_item_01 q 5000` |
| 10.000 GP | `/remote giveitem Fulano game_money_item_01 q 10000` |
| 500 Crown | `/remote giveitem Fulano crown_money_item_01 q 500` |
| 10 moedas de ressurreição | `/remote giveitem Fulano coin_01 q 10` |
| Booster de XP por 7 dias | `/remote giveitem Fulano booster_03 e 7d` |
| Abrir uma Warbox M249 Para para o jogador | `/remote giveitem Fulano random_box_30 u 0` |
| A mesma arma para todos os conectados, por 1 dia | `/remote giveitem @online ar01_shop e 1d` |

O emulador não entrega Cash por item (`cry_money_item_01` existe nos dados, mas não tem tratamento).

## Warbox

O que cada caixa entrega, a chance de cada prêmio e quais têm garantia está em [WARBOX.md](WARBOX.md).
Para abrir uma caixa para um jogador use o nome interno dela (grupo Warbox, mais abaixo) com `u 0`.

## Armas

### Fuzil de assalto (59)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| ACR | `ar19_shop` | Fuzileiro | `d 0` | não |
| ACR | `ar20_shop` | Fuzileiro | `d 0` | não |
| ACR Crown | `ar20_crown02_shop` | Fuzileiro | `d 0` | não |
| ACR Crown | `ar20_crown_shop` | Fuzileiro | `d 0` | não |
| ACR de Ano Novo | `ar20_cny01_shop` | Fuzileiro | `d 0` | não |
| ACR de Natal | `ar20_xmas_shop` | Fuzileiro | `d 0` | não |
| AK-103 | `ar04_default` | Fuzileiro | `d 0` | sim |
| AK-103 Básica | `ar04_set01_shop` | Fuzileiro | `d 0` | não |
| AK-103 City | `ar04_camo04_shop` | Fuzileiro | `d 0` | não |
| AK-103 Shiny metal set | `ar04_camo05_shop` | Fuzileiro | `d 0` | não |
| AK-103 Teste de Recoil & Spread | `ar04_rstest_shop` | Fuzileiro | `d 0` | não |
| AK-47 | `ar22_shop` | Fuzileiro | `d 0` | não |
| Arma de Auto teste | `ar03_auto_test_shop` | Fuzileiro | `d 0` | não |
| Arma teste | `ar03_test_locked_shop` | Fuzileiro | `d 0` | não |
| Arma teste | `ar03_test_shop` | Fuzileiro | `d 0` | não |
| Arma Teste irreparável | `ar03_test_unrepairable_shop` | Fuzileiro | `d 0` | não |
| AS-"VAL" | `ar23_shop` | Fuzileiro | `e 7d` | sim |
| AUG A3 | `ar03_bundle_shop` | Fuzileiro | `d 0` | não |
| AUG A3 | `ar03_shop` | Fuzileiro | `e 90d` | sim |
| CALICO M9551 de Inverno | `ar07_camo02_shop` | Fuzileiro | `d 0` | não |
| CALICO M955A | `ar07_shop` | Fuzileiro | `d 0` | sim |
| Daewoo K2 | `ar09_shop` | Fuzileiro | `d 0` | sim |
| Daewoo K2 Korea Anniversary | `ar09_kra01_shop` | Fuzileiro | `d 0` | não |
| Famas F1 | `ar13_shop` | Fuzileiro | `e 90d` | sim |
| FN F2000 | `ar10_shop` | Fuzileiro | `e 90d` | sim |
| FN F2000 Dragão de Jade | `ar10_set03_shop` | Fuzileiro | `d 0` | não |
| FN F2000 Dragão Escarlate | `ar10_set04_shop` | Fuzileiro | `d 0` | não |
| FN F2000 Dragão Negro | `ar10_set02_shop` | Fuzileiro | `d 0` | não |
| FN SCAR-H | `ar11_shop` | Fuzileiro | `d 0` | não |
| FN SCAR-H Crown | `ar11_crown02_shop` | Fuzileiro | `e 7d` | sim |
| FN SCAR-H Crown | `ar11_crown_shop` | Fuzileiro | `d 0` | não |
| FN-SCAR-H de Aniversário | `ar11_bra02_shop` | Fuzileiro | `d 0` | não |
| Galil AR | `ar17_shop` | Fuzileiro | `d 0` | sim |
| H&K G36K | `ar06_shop` | Fuzileiro | `d 0` | sim |
| H&K G36K Anti-Ciborgue | `ar06_hlw01_shop` | Fuzileiro | `d 0` | não |
| H&K G36K Jungle | `ar06_camo03_shop` | Fuzileiro | `d 0` | não |
| Item de teste de Arma | `ar03_test_premium_shop` | Fuzileiro | `d 0` | não |
| M16A4 | `ar12_shop` | Fuzileiro | `d 0` | não |
| M4A1 | `ar02_shop` | Fuzileiro | `d 0` | não |
| M4A1 | `ar02_tutor` | todas | `d 0` | não |
| M4A1 de Aniversário | `ar02_eua01_shop` | Fuzileiro | `d 0` | não |
| M4A1 de Aniversário | `ar02_set01_shop` | Fuzileiro | `d 0` | não |
| M4A1 de Inverno | `ar02_camo02_shop` | Fuzileiro | `d 0` | não |
| M4A1 U.S. set | `ar02_camo07_shop` | Fuzileiro | `d 0` | não |
| SIG 551 | `ar08_shop` | Fuzileiro | `e 90d` | sim |
| Sturmgewehr 44 | `ar41_shop` | Fuzileiro | `d 0` | não |
| TAR-21 do Campeão | `ar01_bra01_shop` | Fuzileiro | `d 0` | não |
| Tavor TAR-21 | `ar01_shop` | Fuzileiro | `d 0` | sim |
| Tavor TAR-21 Steam set | `ar01_steam01_shop` | Fuzileiro | `d 0` | não |
| Test Autobusrt Item | `ar13_test_autoburst_shop` | Fuzileiro | `d 0` | não |
| Type 97 | `ar16_shop` | Fuzileiro | `d 0` | não |
| Type 97 China set | `ar16_camo06_shop` | Fuzileiro | `d 0` | não |
| Type 97 Crown | `ar16_crown02_shop` | Fuzileiro | `e 7d` | sim |
| Type 97B | `ar15_shop` | Fuzileiro | `d 0` | não |
| XM8 | `ar05_shop` | Fuzileiro | `e 7d` | sim |
| (sem nome nos textos) | `ar07_skin_test_shop` | Fuzileiro | `d 0` | não |
| (sem nome nos textos) | `ar10_skin_test_shop` | Fuzileiro | `d 0` | não |
| (sem nome nos textos) | `ar11_gc01_shop` | Fuzileiro | `d 0` | não |
| (sem nome nos textos) | `ar11_rua01_shop` | Fuzileiro | `d 0` | não |

### Metralhadora (24)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| AUG A3 H_bar | `mg08_shop` | Fuzileiro | `d 0` | não |
| AUG A3 H_bar de Inverno | `mg08_camo02_shop` | Fuzileiro | `d 0` | não |
| Daewoo K3 | `mg03_shop` | Fuzileiro | `d 0` | sim |
| H&K G36 MG Anti-Ciborgue | `mg06_hlw01_shop` | Fuzileiro | `d 0` | não |
| H&K MG36 | `mg06_shop` | Fuzileiro | `d 0` | sim |
| HK 23E | `mg10_shop` | Fuzileiro | `d 0` | não |
| M16A2 LMG | `mg21_shop` | Fuzileiro | `d 0` | sim |
| M240B | `mg01_shop` | Fuzileiro | `d 0` | não |
| M240B | `mg01_tutorial` | todas | `d 0` | não |
| M240B | `mg18_shop` | Fuzileiro | `d 0` | não |
| M240B Crown | `mg01_crown02_shop` | Fuzileiro | `d 0` | não |
| M240B de Natal | `mg01_xmas_shop` | Fuzileiro | `d 0` | não |
| M249 Para | `mg07_shop` | Fuzileiro | `d 0` | não |
| M249 Para Gold | `mg07_gold01_shop` | Fuzileiro | `d 0` | não |
| M60E4 | `mg12_shop` | Fuzileiro | `e 7d` | sim |
| Metralhadora 11 | `mg11_shop` | Fuzileiro | `d 0` | não |
| MG3 | `mg09_shop` | Fuzileiro | `d 0` | não |
| MG3 Spec Ops Mk01 | `mg09_zsd01_shop` | Fuzileiro | `d 0` | não |
| MG4 | `mg02_default` | Fuzileiro | `d 0` | sim |
| RPK | `mg04_shop` | Fuzileiro | `d 0` | sim |
| RPK Básica | `mg04_set01_shop` | Fuzileiro | `d 0` | não |
| SA-16 | `arl01_tutor` | todas | `d 0` | não |
| The RPK Spec Ops Mk01 | `mg04_zsd01_shop` | Fuzileiro | `d 0` | não |
| XM8 LMG | `mg05_shop` | Fuzileiro | `d 0` | sim |

### Escopeta (61)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| AA-12 | `shg21_shop` | Médico | `d 0` | não |
| AA-12 do Campeão | `shg21_bra01_shop` | Médico | `d 0` | não |
| AA-12 Spec Ops Mk01 | `shg21_zsd01_shop` | Médico | `d 0` | não |
| Anakon Semi-Auto shotgun | `shg30_bundle_shop` | Médico | `d 0` | não |
| Anakon Semi-Auto shotgun | `shg30_shop` | Médico | `e 90d` | sim |
| Benelli M4 Super 90 | `shg22_shop` | Médico | `d 0` | sim |
| Benelli M4 Super 90 de Aniversário | `shg22_bra02_shop` | Médico | `d 0` | não |
| Benelli Nova tactical | `shg15_shop` | Médico | `d 0` | sim |
| Benelli Nova tactical de Inverno | `shg15_camo02_shop` | Médico | `d 0` | não |
| Cobray Striker | `shg11_shop` | Médico | `e 90d` | sim |
| Cobray Striker de Aniversário | `shg11_set01_shop` | Médico | `d 0` | não |
| Cobray Striker de Ano Novo | `shg11_cny01_shop` | Médico | `d 0` | não |
| Cobray Striker de Natal | `shg11_xmas_shop` | Médico | `d 0` | não |
| Cobray Striker Jungle | `shg11_camo03_shop` | Médico | `d 0` | não |
| Crye Precision SIX12 | `shg32_shop` | Médico | `d 0` | não |
| Fabarm S.A.T. 8 Pro | `shg35_shop` | Médico | `d 0` | não |
| Fabarm S.A.T. 8 Pro Gold | `shg35_gold01_shop` | Médico | `d 0` | não |
| Franchi SPAS-15 | `shg28_shop` | Médico | `e 90d` | sim |
| Hawk Pump | `shg12_shop` | Médico | `d 0` | sim |
| Hawk Pump China set | `shg12_camo06_shop` | Médico | `d 0` | não |
| Hawk Pump City | `shg12_camo04_shop` | Médico | `d 0` | não |
| Hawk Pump Navy Blue | `shg12_clr01_shop` | Médico | `d 0` | não |
| HMGL32A7 "Oblivion" | `gl01_zsd01_shop` | todas | `d 0` | não |
| Jackhammer | `shg02_shop` | Médico | `d 0` | sim |
| Jackhammer Dragão de Jade | `shg02_set03_shop` | Médico | `d 0` | não |
| Jackhammer Dragão Escarlate | `shg02_set04_shop` | Médico | `d 0` | não |
| Jackhammer Dragão Negro | `shg02_set02_shop` | Médico | `d 0` | não |
| Kel-Tec Shotgun | `shg13_shop` | Médico | `e 90d` | sim |
| MC 255 12 | `shg10_shop` | Médico | `d 0` | sim |
| MC 255 12 de Inverno | `shg10_camo02_shop` | Médico | `d 0` | não |
| Mossberg 500 C | `shg08_shop` | Médico | `d 0` | não |
| Mossberg 500 Custom Crown | `shg08_crown02_shop` | Médico | `e 7d` | sim |
| Remington 870 CB | `shg09_shop` | Médico | `d 0` | sim |
| Remington 870 CB de Aniversário | `shg09_eua01_shop` | Médico | `d 0` | não |
| Remington 870 CB Steam set | `shg09_steam01_shop` | Médico | `d 0` | não |
| Remington 870 R.A.S. | `shg33_shop` | Médico | `d 0` | não |
| Remington Model 870 | `shg01_default` | Médico | `d 0` | não |
| Remington Model 870 U.S. set | `shg01_camo07_shop` | Médico | `d 0` | não |
| RMB-93 combat shotgun | `shg20_shop` | Médico | `d 0` | não |
| Saiga | `shg03_shop` | Médico | `d 0` | sim |
| Saiga Bullpap Mk.60 Mod | `shg07_zsd01_shop` | Médico | `d 0` | não |
| Saiga Bullpup | `shg07_shop` | Médico | `d 0` | não |
| Saiga Bullpup Crown | `shg07_crown02_shop` | Médico | `e 7d` | sim |
| Saiga Bullpup Crown | `shg07_crown_shop` | Médico | `d 0` | não |
| Saiga de Inverno | `shg03_camo02_shop` | Médico | `d 0` | não |
| Saiga Shiny metal set | `shg03_camo05_shop` | Médico | `d 0` | não |
| SPAS-12 | `shg06_shop` | Médico | `d 0` | sim |
| SPAS-12 | `shg18_shop` | Médico | `d 0` | não |
| SPAS-12 Anti-Ciborgue | `shg06_hlw01_shop` | Médico | `d 0` | não |
| SPAS-12 Crown | `shg06_crown02_shop` | Médico | `d 0` | não |
| SPAS-12 Crown | `shg06_crown_shop` | Médico | `d 0` | não |
| SPAS-12 de Natal | `shg06_xmas_shop` | Médico | `d 0` | não |
| SRM 1216 | `shg27_shop` | Médico | `d 0` | sim |
| USAS-12 | `shg05_shop` | Médico | `d 0` | não |
| USAS-12 Korea Anniversary | `shg05_kra01_shop` | Médico | `d 0` | não |
| UTAS UTS-15 | `shg26_shop` | Médico | `e 7d` | sim |
| VEPR | `shg04_shop` | Médico | `d 0` | sim |
| VEPR Básica | `shg04_set01_shop` | Médico | `d 0` | não |
| Win 1897 Trench Gun | `shg31_shop` | Médico | `d 0` | não |
| (sem nome nos textos) | `shg22_gc01_shop` | Médico | `d 0` | não |
| (sem nome nos textos) | `shg22_rua01_shop` | Médico | `d 0` | não |

### Submetralhadora (61)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| ACR CQB | `smg25_shop` | Engenheiro | `d 0` | não |
| AK-9 | `smg06_shop` | Engenheiro | `d 0` | sim |
| AK-9 de Aniversário | `smg06_set01_shop` | Engenheiro | `d 0` | não |
| AK-9 Shiny metal set | `smg06_camo05_shop` | Engenheiro | `d 0` | não |
| AUG A3 9mm XS | `smg11_shop` | Engenheiro | `d 0` | sim |
| AUG A3 9mm XS de Inverno | `smg11_camo02_shop` | Engenheiro | `d 0` | não |
| AUG A3 9mm XS Steam set | `smg11_steam01_shop` | Engenheiro | `d 0` | não |
| B&T MP-9 | `smg24_shop` | Engenheiro | `e 7d` | sim |
| Beretta MX4 Storm | `smg26_shop` | Engenheiro | `e 7d` | sim |
| Calico M960A | `smg05_bundle_shop` | Engenheiro | `d 0` | não |
| Calico M960A | `smg05_shop` | Engenheiro | `e 90d` | sim |
| Daewoo K1 | `smg12_shop` | Engenheiro | `d 0` | sim |
| Daewoo K1 | `smg22_shop` | Engenheiro | `d 0` | não |
| Daewoo K1 Crown | `smg12_crown_shop` | Engenheiro | `d 0` | não |
| Daewoo K1 de Ano Novo | `smg12_cny01_shop` | Engenheiro | `d 0` | não |
| Daewoo K1 de Natal | `smg12_xmas_shop` | Engenheiro | `d 0` | não |
| Daewoo K1 do Campeão | `smg12_bra01_shop` | Engenheiro | `d 0` | não |
| Daewoo K7 | `smg14_shop` | Engenheiro | `d 0` | não |
| Daewoo K7 Korea Anniversary | `smg14_kra01_shop` | Engenheiro | `d 0` | não |
| FN P90 | `smg09_shop` | Engenheiro | `d 0` | sim |
| FN P90 de Inverno | `smg09_camo02_shop` | Engenheiro | `d 0` | não |
| H&K G36C | `smg07_shop` | Engenheiro | `d 0` | sim |
| H&K G36C Anti-Ciborgue | `smg07_hlw01_shop` | Engenheiro | `d 0` | não |
| H&K MP5 | `smg04_shop` | Engenheiro | `d 0` | não |
| H&K MP5 de Inverno | `smg04_camo02_shop` | Engenheiro | `d 0` | não |
| H&K MP7 | `smg01_shop` | Engenheiro | `d 0` | sim |
| H&K MP7 Jungle | `smg01_camo03_shop` | Engenheiro | `d 0` | não |
| H&K UMP | `smg17_shop` | Engenheiro | `d 0` | não |
| H&K UMP Crown | `smg17_crown02_shop` | Engenheiro | `e 7d` | sim |
| H&K UMP de Aniversário | `smg17_eua01_shop` | Engenheiro | `d 0` | não |
| JS 9mm | `smg30_shop` | Engenheiro | `e 90d` | sim |
| JS 9mm China set | `smg30_camo06_shop` | Engenheiro | `d 0` | não |
| JS 9mm Mk.60 Mod | `smg30_zsd01_shop` | Engenheiro | `d 0` | não |
| Kriss super V | `smg03_default` | Engenheiro | `d 0` | sim |
| Kriss super V | `smg21_shop` | Engenheiro | `d 0` | não |
| Kriss super V Básica | `smg03_set01_shop` | Engenheiro | `d 0` | não |
| Kriss super V City | `smg03_camo04_shop` | Engenheiro | `d 0` | não |
| Kriss super V Crown | `smg03_crown02_shop` | Engenheiro | `e 7d` | sim |
| Kriss super V Crown | `smg03_crown_shop` | Engenheiro | `d 0` | não |
| Kriss super V de Natal | `smg03_xmas_shop` | Engenheiro | `d 0` | não |
| M4 CQB | `smg13_shop` | Engenheiro | `d 0` | sim |
| M4 CQB Dragão de Jade | `smg13_set03_shop` | Engenheiro | `d 0` | não |
| M4 CQB Dragão Escarlate | `smg13_set04_shop` | Engenheiro | `d 0` | não |
| M4 CQB Dragão Negro | `smg13_set02_shop` | Engenheiro | `d 0` | não |
| M4 CQB Platinum | `smg13_camo01_shop` | Engenheiro | `d 0` | não |
| M4 CQB U.S. set | `smg13_camo07_shop` | Engenheiro | `d 0` | não |
| Mini Uzi | `smg02_shop` | Engenheiro | `d 0` | sim |
| MPA 10SST-X | `smg15_shop` | Engenheiro | `e 90d` | sim |
| PP-19 Bizon | `smg18_shop` | Engenheiro | `d 0` | sim |
| SCAR-L PDW | `smg31_shop` | Engenheiro | `d 0` | não |
| SCAR-L PDW Gold | `smg31_gold01_shop` | Engenheiro | `d 0` | não |
| Shpagin PPSh-41 | `smg41_ww2_shop` | Engenheiro | `d 0` | não |
| SIG 552 | `smg23_shop` | Engenheiro | `e 90d` | sim |
| Skorpion vz. 83 | `smg16_shop` | Engenheiro | `d 0` | não |
| Tavor CTAR-21 | `smg10_shop` | Engenheiro | `d 0` | não |
| Tavor CTAR-21 Crown | `smg10_crown_shop` | Engenheiro | `d 0` | não |
| XM8 Compact | `smg08_shop` | Engenheiro | `d 0` | não |
| XM8 Compact de Aniversário | `smg08_bra02_shop` | Engenheiro | `d 0` | não |
| (sem nome nos textos) | `smg08_gc01_shop` | Engenheiro | `d 0` | não |
| (sem nome nos textos) | `smg08_rua01_shop` | Engenheiro | `d 0` | não |
| (sem nome nos textos) | `smg23_test_shop` | Engenheiro | `d 0` | não |

### Fuzil de precisão (58)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Accuracy International AX308 | `sr31_shop` | Sniper | `d 0` | não |
| ACR SPR | `sr25_shop` | Sniper | `d 0` | sim |
| ALPINE | `sr03_shop` | Sniper | `d 0` | sim |
| Alpine de Natal | `sr03_xmas_shop` | Sniper | `d 0` | não |
| ALPINE Steam set | `sr03_steam01_shop` | Sniper | `d 0` | não |
| AMP DSR-1 | `sr17_shop` | Sniper | `d 0` | sim |
| AS50 | `sr04_shop` | Sniper | `d 0` | não |
| AS50 Crown | `sr04_crown02_shop` | Sniper | `e 7d` | sim |
| AS50 Crown | `sr04_crown_shop` | Sniper | `d 0` | não |
| AS50 Crown | `sr20_shop` | Sniper | `d 0` | não |
| AS50 de Ano Novo | `sr04_cny01_shop` | Sniper | `d 0` | não |
| AS50 de Natal | `sr04_xmas_shop` | Sniper | `d 0` | não |
| AWM | `sr14_shop` | Sniper | `d 0` | não |
| AWM Básica | `sr14_set01_shop` | Sniper | `d 0` | não |
| AWM de Aniversário | `sr14_eua01_shop` | Sniper | `d 0` | não |
| AWM de Inverno | `sr14_camo02_shop` | Sniper | `d 0` | não |
| AWM do Campeão | `sr14_bra01_shop` | Sniper | `d 0` | não |
| AWM Korea Anniversary | `sr14_kra01_shop` | Sniper | `d 0` | não |
| AX308 Gold | `sr31_gold01_shop` | Sniper | `d 0` | não |
| Barrett M107 | `sr15_shop` | Sniper | `d 0` | sim |
| Barrett M107 de Aniversário | `sr15_bra02_shop` | Sniper | `d 0` | não |
| Barrett M98B | `sr16_shop` | Sniper | `e 90d` | sim |
| Calico M951S | `sr07_shop` | Sniper | `d 0` | não |
| CheyTac M200 | `sr08_bundle_shop` | Sniper | `d 0` | não |
| CheyTac M200 | `sr08_shop` | Sniper | `e 90d` | sim |
| CheyTac M200 de Inverno | `sr08_camo02_shop` | Sniper | `d 0` | não |
| CheyTac M200 Dragão de Jade | `sr08_set03_shop` | Sniper | `d 0` | não |
| CheyTac M200 Dragão Escarlate | `sr08_set04_shop` | Sniper | `d 0` | não |
| CheyTac M200 Dragão Negro | `sr08_set02_shop` | Sniper | `d 0` | não |
| Dragunov SR | `sr02_default` | Sniper | `d 0` | não |
| Dragunov SR Jungle | `sr02_camo03_shop` | Sniper | `d 0` | não |
| Dragunov SR Shiny metal set | `sr02_camo05_shop` | Sniper | `d 0` | não |
| DSA sa58 spr | `sr32_shop` | Sniper | `d 0` | não |
| H&K SL8 | `sr06_shop` | Sniper | `d 0` | sim |
| H&K SL8 Anti-Ciborgue | `sr06_hlw01_shop` | Sniper | `d 0` | não |
| M16 SPR Custom | `sr23_shop` | Sniper | `d 0` | sim |
| M16 SPR Custom U.S. set | `sr23_camo07_shop` | Sniper | `d 0` | não |
| McMillan CS5 | `sr09_shop` | Sniper | `d 0` | não |
| MK 14 EBR | `sr13_shop` | Sniper | `d 0` | não |
| Mk14 EBR Crown | `sr13_crown02_shop` | Sniper | `e 7d` | sim |
| MK14 EBR Mk.60 Mod | `sr13_zsd01_shop` | Sniper | `d 0` | não |
| Mosin Model 1891/30 | `sr41_shop` | Sniper | `d 0` | não |
| QBU-88 | `sr30_shop` | Sniper | `e 7d` | sim |
| QBU-88 China set | `sr30_camo06_shop` | Sniper | `d 0` | não |
| Rifle de sniper 10 | `sr10_shop` | Sniper | `d 0` | não |
| Rifle de sniper 24 | `sr24_shop` | Sniper | `d 0` | não |
| SIG 550 | `sr22_shop` | Sniper | `d 0` | sim |
| SIG 550 City | `sr22_camo04_shop` | Sniper | `d 0` | não |
| Tavor STAR-21 | `sr12_shop` | Sniper | `d 0` | não |
| Tavor STAR-21 Navy Blue | `sr12_clr01_shop` | Sniper | `d 0` | sim |
| TBD | `sr11_shop` | Sniper | `d 0` | não |
| VSS Vintorez | `sr01_shop` | Sniper | `e 90d` | sim |
| VSS Vintorez de Aniversário | `sr01_set01_shop` | Sniper | `d 0` | não |
| Walther WA 2000 | `sr26_shop` | Sniper | `d 0` | sim |
| XM8 Sharpshooter | `sr05_shop` | Sniper | `d 0` | sim |
| XM8 Sharpshooter de Inverno | `sr05_camo02_shop` | Sniper | `d 0` | não |
| (sem nome nos textos) | `sr15_gc01_shop` | Sniper | `d 0` | não |
| (sem nome nos textos) | `sr15_rua01_shop` | Sniper | `d 0` | não |

### Pistola (58)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Beretta M9 | `pt07_shop` | todas | `d 0` | sim |
| Beretta M9 | `pt19_shop` | todas | `d 0` | não |
| Beretta M9 Crown | `pt07_crown02_shop` | todas | `d 0` | não |
| Beretta M9 Crown | `pt07_crown_shop` | todas | `d 0` | não |
| Beretta M9 de Aniversário | `pt07_eua01_shop` | todas | `d 0` | não |
| Beretta M9 de Natal | `pt07_xmas_shop` | todas | `d 0` | não |
| Beretta M9 U.S. set | `pt07_camo07_shop` | todas | `d 0` | não |
| Beretta M93R | `pt15_shop` | todas | `d 0` | sim |
| Bombinha de Natal | `pt28_shop` | todas | `d 0` | não |
| Browning 35 Hi-Power | `pt17_shop` | todas | `d 0` | não |
| Browning High Power | `pt05_shop` | todas | `d 0` | não |
| Calico M900 | `pt04_shop` | todas | `d 0` | sim |
| COLT Python Elite | `pt02_shop` | todas | `d 0` | sim |
| Daewoo K5 | `pt08_shop` | todas | `d 0` | sim |
| Daewoo K5 Korea Anniversary | `pt08_kra01_shop` | todas | `d 0` | não |
| Desert Eagle | `pt01_default` | todas | `d 0` | não |
| Desert Eagle | `pt18_shop` | todas | `d 0` | não |
| Desert Eagle Camo | `pt01_camo01_shop` | todas | `d 0` | não |
| Desert Eagle Crown | `pt01_crown02_shop` | todas | `e 7d` | sim |
| Desert Eagle Crown | `pt01_crown_shop` | todas | `d 0` | não |
| Desert Eagle de Ano Novo | `pt01_cny01_shop` | todas | `d 0` | não |
| Desert Eagle de Natal | `pt01_xmas_shop` | todas | `d 0` | não |
| Desert Eagle do Campeão | `pt01_bra01_shop` | todas | `d 0` | não |
| Desert Eagle Gold | `pt01_gold01_shop` | todas | `d 0` | não |
| FN Five-seveN | `pt22_shop` | todas | `d 0` | sim |
| Glock 18C | `pt21_shop` | todas | `d 0` | não |
| Glock 18c Crown | `pt21_crown02_shop` | todas | `e 7d` | sim |
| Glock 18C Platinum | `pt21_camo01_shop` | todas | `d 0` | não |
| Gun-Glove! | `pt66_shop` | todas | `d 0` | não |
| H&K USP | `pt03_bundle_shop` | todas | `d 0` | não |
| H&K USP | `pt03_shop` | todas | `e 90d` | sim |
| H&K USP de Inverno | `pt03_camo02_shop` | todas | `d 0` | não |
| Hidro-Desintegrador | `pt29_fld01_shop` | todas | `d 0` | não |
| Luger | `pt41_ww2_shop` | todas | `d 0` | não |
| M1911A1 | `pt16_shop` | todas | `e 7d` | sim |
| Mateba Autorevolver | `pt26_shop` | todas | `e 90d` | sim |
| Mateba Dragão de Jade | `pt26_set03_shop` | todas | `d 0` | não |
| Mateba Dragão Escarlate | `pt26_set04_shop` | todas | `d 0` | não |
| Mateba Dragão Negro | `pt26_set02_shop` | todas | `d 0` | não |
| MP-443 Grach | `pt27_shop` | todas | `d 0` | não |
| Nagant M1895 | `pt24_shop` | todas | `d 0` | não |
| Pistola 09 | `pt09_shop` | todas | `d 0` | não |
| Pistola 13 | `pt13_shop` | todas | `d 0` | não |
| QSZ-92 | `pt23_shop` | todas | `d 0` | não |
| QSZ-92 China set | `pt23_camo06_shop` | todas | `d 0` | não |
| RHINO 60DS | `pt25_shop` | todas | `e 7d` | sim |
| SIG Sauer P226 C | `pt14_shop` | todas | `d 0` | não |
| Stechkin APS | `pt10_shop` | todas | `d 0` | não |
| Stechkin APS Anti-Ciborgue | `pt10_hlw01_shop` | todas | `d 0` | não |
| Stechkin APS Shiny metal set | `pt10_camo05_shop` | todas | `d 0` | não |
| Steyr M9A1 | `pt06_shop` | todas | `d 0` | sim |
| Steyr M9A1 de Inverno | `pt06_camo02_shop` | todas | `d 0` | não |
| Taurus 4510 Judge | `pt11_shop` | todas | `d 0` | não |
| Walther P99 | `pt12_shop` | todas | `d 0` | não |
| (sem nome nos textos) | `pt01_tutor` | todas | `d 0` | não |
| (sem nome nos textos) | `pt06_test_shop` | todas | `d 0` | não |
| (sem nome nos textos) | `pt08_test_shop` | todas | `d 0` | não |
| (sem nome nos textos) | `pt30_pink01_shop` | todas | `d 0` | não |

### Corpo a corpo (29)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Army Knife | `kn04` | todas | `e 90d` | sim |
| Army Knife Anti-Ciborgue | `kn04_hlw01` | todas | `d 0` | não |
| Black Hawk | `kn03` | todas | `d 0` | não |
| Black Hawk Spec Ops Mk01 | `kn03_zsd01` | todas | `d 0` | não |
| Cleaver | `kn15` | todas | `d 0` | não |
| Dreadful Cleaver | `kn15_hlw01` | todas | `d 0` | não |
| Espada Justiceira | `kn44_fld01` | todas | `d 0` | não |
| Executor Knife | `kn01` | todas | `d 0` | não |
| Faca Clássica Soviética | `kn43_vdv` | todas | `d 0` | não |
| Faca de Gelo | `kn02_xmas` | todas | `d 0` | não |
| Faca Doce | `kn03_xmas` | todas | `d 0` | não |
| Foice | `kn41_ww2` | todas | `d 0` | não |
| ICE-AXE | `kn14` | todas | `d 0` | não |
| KA-BAR Kukri Machete | `kn07` | todas | `d 0` | não |
| KA-BAR TDI LEK | `kn08` | todas | `d 0` | não |
| KA-BAR Utility Knife | `kn06` | todas | `d 0` | não |
| Katana | `kn13` | todas | `d 0` | não |
| Katana Anti-Ciborgue | `kn13_zsd01` | todas | `d 0` | não |
| Machado Tático | `kn16` | todas | `d 0` | não |
| Machado Tático Gold | `kn16_gold01` | todas | `d 0` | não |
| Martelo | `kn42_ww2` | todas | `d 0` | não |
| Martelo de Madeira | `kn42_viet` | todas | `d 0` | não |
| S&W Survival Tanto Blade | `kn10` | todas | `e 90d` | sim |
| Sapper Shovel | `kn05` | todas | `d 0` | sim |
| Sapper shovel de Inverno | `kn05_camo02` | todas | `d 0` | não |
| Ultra Marine | `kn02` | todas | `d 0` | sim |
| Ultra Marine de Ano Novo | `kn02_cny01` | todas | `d 0` | não |
| (sem nome nos textos) | `kn02_skin_test` | todas | `d 0` | não |
| (sem nome nos textos) | `kn02_test` | todas | `d 0` | não |

### Arma especial de missão (12)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Arma teste | `ar03_test_pve_shop` | todas | `d 0` | não |
| AUG A3 H_bar Forças Especiais | `mg08_zsd01_shop` | todas | `d 0` | não |
| FCG-R3 | `rg01_zsd01_shop` | todas | `d 0` | não |
| FCG-R3 K1 | `rg01_shop` | todas | `d 0` | não |
| H&K MG36 Forças Especiais | `mg06_zsd01_shop` | todas | `d 0` | não |
| Jackhammer Forças Especiais | `shg02_zsd01_shop` | todas | `d 0` | não |
| Katana Mk.60 Mod | `kn13_zsd02` | todas | `d 0` | não |
| M32A1 | `gl01_shop` | todas | `d 0` | não |
| M60E4 Mk.60 Mod | `mg12_zsd01_shop` | todas | `d 0` | não |
| USAS-12 Forças Especiais | `shg05_zsd01_shop` | todas | `d 0` | não |
| VEPR Forças Especiais | `shg04_zsd01_shop` | todas | `d 0` | não |
| VSS Vintorez Forças Especiais | `sr01_zsd01_shop` | todas | `d 0` | não |

## Equipamento

### Capacete (54)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Boina | `sniper_helmet_1may_01` | Sniper | `d 0` | não |
| Boina Azul | `shared_helmet_vdv_01` | todas | `d 0` | não |
| Boina de Garrison | `sniper_helmet_ww2_01` | Sniper | `d 0` | não |
| Boina NS | `sniper_helmet_1may_01_ns` | Sniper | `d 0` | não |
| Capacete Avançado | `engineer_helmet_02` | Engenheiro | `d 0` | sim |
| Capacete Avançado | `medic_helmet_03` | Médico | `d 0` | sim |
| Capacete Avançado | `sniper_helmet_03` | Sniper | `d 0` | sim |
| Capacete Avançado | `soldier_helmet_01` | Fuzileiro | `d 0` | sim |
| Capacete Crown | `engineer_helmet_crown_01` | Engenheiro | `d 0` | não |
| Capacete Crown | `engineer_helmet_crown_02` | Engenheiro | `e 7d` | sim |
| Capacete Crown | `medic_helmet_crown_01` | Médico | `d 0` | não |
| Capacete Crown | `medic_helmet_crown_02` | Médico | `e 7d` | sim |
| Capacete Crown | `sniper_helmet_crown_01` | Sniper | `d 0` | não |
| Capacete Crown | `sniper_helmet_crown_02` | Sniper | `e 7d` | sim |
| Capacete Crown | `soldier_helmet_crown_01` | Fuzileiro | `d 0` | não |
| Capacete Crown | `soldier_helmet_crown_02` | Fuzileiro | `e 7d` | sim |
| Capacete de Halloween | `shared_helmet_hlw_01` | todas | `d 0` | não |
| Capacete de Halloween Ver.2 | `shared_helmet_hlw_02` | todas | `d 0` | não |
| Capacete de Minerador | `soldier_helmet_1may_01` | Fuzileiro | `d 0` | não |
| Capacete de Municiador | `engineer_helmet_ww2_01` | Engenheiro | `d 0` | não |
| Capacete de Natal | `engineer_helmet_xmas_01` | Engenheiro | `d 0` | não |
| Capacete de Natal | `medic_helmet_xmas_01` | Médico | `d 0` | não |
| Capacete de Natal | `sniper_helmet_xmas_01` | Sniper | `d 0` | não |
| Capacete de Natal | `soldier_helmet_xmas_01` | Fuzileiro | `d 0` | não |
| Capacete de Sapador | `engineer_helmet_04` | Engenheiro | `d 0` | sim |
| Capacete de Sapador | `medic_helmet_05` | Médico | `d 0` | sim |
| Capacete de Sapador | `sniper_helmet_02` | Sniper | `d 0` | sim |
| Capacete de Sapador | `soldier_helmet_04` | Fuzileiro | `d 0` | sim |
| Capacete de Tripulante | `medic_helmet_1may_01` | Médico | `d 0` | não |
| Capacete do Exército Vermelho | `soldier_helmet_ww2_01` | Fuzileiro | `d 0` | não |
| Capacete do Natal Tenebroso | `engineer_helmet_xmas_02` | Engenheiro | `d 0` | não |
| Capacete do Natal Tenebroso | `medic_helmet_xmas_02` | Médico | `d 0` | não |
| Capacete do Natal Tenebroso | `sniper_helmet_xmas_02` | Sniper | `d 0` | não |
| Capacete do Natal Tenebroso | `soldier_helmet_xmas_02` | Fuzileiro | `d 0` | não |
| Capacete Padrão | `engineer_helmet_01` | Engenheiro | `d 0` | não |
| Capacete Padrão | `medic_helmet_01` | Médico | `d 0` | não |
| Capacete Padrão | `sniper_helmet_01` | Sniper | `d 0` | não |
| Capacete Padrão | `soldier_helmet_05` | Fuzileiro | `d 0` | não |
| Capacete Superior | `engineer_helmet_05` | Engenheiro | `d 0` | não |
| Capacete Superior | `medic_helmet_04` | Médico | `d 0` | não |
| Capacete Superior | `sniper_helmet_04` | Sniper | `d 0` | não |
| Capacete Superior | `soldier_helmet_06` | Fuzileiro | `d 0` | não |
| Capacete Tático | `engineer_helmet_03` | Engenheiro | `d 0` | sim |
| Capacete Tático | `medic_helmet_02` | Médico | `d 0` | sim |
| Capacete Tático | `soldier_helmet_02` | Fuzileiro | `d 0` | sim |
| Capacete Warchief de Engenheiro | `engineer_helmet_07` | Engenheiro | `d 0` | sim |
| Capacete Warchief de Fuzileiro | `soldier_helmet_07` | Fuzileiro | `d 0` | sim |
| Capacete Warchief de Médico | `medic_helmet_07` | Médico | `d 0` | sim |
| Capacete Warchief de Sniper | `sniper_helmet_07` | Sniper | `d 0` | sim |
| Headphones de Minerador | `engineer_helmet_1may_01` | Engenheiro | `d 0` | não |
| Máscara de Ciborgue | `shared_helmet_zsd_01` | todas | `d 0` | não |
| Máscara Dread | `shared_helmet_hlw_03` | todas | `d 0` | não |
| Ushanka | `medic_helmet_ww2_01` | Médico | `d 0` | não |
| (sem nome nos textos) | `soldier_helmet_04_test` | Fuzileiro | `d 0` | não |

### Colete (35)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Colete "Arma" | `shared_vest_02` | todas | `e 90d` | sim |
| Colete "Arma-II" | `medic_vest_01` | Médico | `d 0` | sim |
| Colete "Atlant" | `sniper_vest_01` | Sniper | `d 0` | sim |
| Colete "Corundum" | `shared_vest_04` | todas | `d 0` | sim |
| Colete "Diamon-II" | `engineer_vest_02` | Engenheiro | `d 0` | sim |
| Colete "Gidra-II" | `soldier_vest_02` | todas | `d 0` | não |
| Colete "Gladiator-II" | `soldier_vest_01` | Fuzileiro | `d 0` | sim |
| Colete "Hawk" | `sniper_vest_03` | Sniper | `d 0` | sim |
| Colete "Komodo" | `engineer_vest_03` | Engenheiro | `d 0` | sim |
| Colete "Python" | `soldier_vest_03` | Fuzileiro | `d 0` | sim |
| Colete "Rhino" | `medic_vest_03` | Médico | `d 0` | sim |
| Colete "Titan-II" | `shared_vest_07` | todas | `e 90d` | sim |
| Colete anticorpo a corpo | `shared_vest_05` | todas | `d 0` | não |
| Colete Antiexplosivo | `shared_vest_03` | todas | `d 0` | não |
| Colete Antisniper | `engineer_vest_01` | Engenheiro | `d 0` | sim |
| Colete Crown | `shared_vest_crown_01` | todas | `d 0` | não |
| Colete Crown | `shared_vest_crown_02` | todas | `e 7d` | sim |
| Colete da II Guerra Mundial | `shared_vest_ww2_01` | todas | `d 0` | não |
| Colete de Halloween | `shared_vest_hlw_01` | todas | `d 0` | não |
| Colete de Halloween Ver.2 | `shared_vest_hlw_02` | todas | `d 0` | não |
| Colete de Natal | `shared_vest_xmas_01` | todas | `d 0` | não |
| Colete de Trabalhador | `shared_vest_1may_01` | todas | `d 0` | não |
| Colete Especial | `medic_vest_02` | Médico | `d 0` | sim |
| Colete Especial | `shared_vest_08` | Fuzileiro | `d 0` | sim |
| Colete Especial | `sniper_vest_02` | Sniper | `d 0` | sim |
| Colete Extraforte | `shared_vest_06` | todas | `d 0` | sim |
| Colete Multiuso "Raid" | `shared_vest_rua_01` | todas | `d 0` | não |
| Colete Padrão | `shared_vest_01` | todas | `d 0` | não |
| Colete Warchief de Engenheiro | `engineer_vest_04` | Engenheiro | `d 0` | sim |
| Colete Warchief de Fuzileiro | `soldier_vest_04` | Fuzileiro | `d 0` | sim |
| Colete Warchief de Médico | `medic_vest_04` | Médico | `d 0` | sim |
| Colete Warchief de Sniper | `sniper_vest_04` | Sniper | `d 0` | sim |
| Colete “Runner” de Aniversário | `shared_vest_bra_01` | todas | `d 0` | não |
| Paraquedas D-6 | `shared_vest_vdv_01` | todas | `d 0` | não |
| Test premium armor Item | `shared_vest_test_premium_01` | todas | `d 0` | não |

### Luvas (21)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Luvas Crown | `shared_hands_crown_01` | todas | `d 0` | não |
| Luvas Crown | `shared_hands_crown_02` | todas | `e 7d` | sim |
| Luvas de Assalto | `shared_hands_06` | todas | `d 0` | sim |
| Luvas de Combate | `shared_hands_04` | todas | `e 90d` | sim |
| Luvas de corpo a corpo | `shared_hands_03` | todas | `d 0` | sim |
| Luvas de Derrubada | `soldier_hands_01` | todas | `d 0` | sim |
| Luvas de Engenheiro | `engineer_hands_01` | Engenheiro | `d 0` | sim |
| Luvas de Escalar Crown | `engineer_hands_crown_01` | Sniper | `d 0` | não |
| Luvas de Fuzileiro | `soldier_hands_03` | Fuzileiro | `d 0` | sim |
| Luvas de Kevlar | `shared_hands_05` | todas | `e 90d` | sim |
| Luvas de Médico | `medic_hands_01` | Médico | `d 0` | sim |
| Luvas de Natal | `shared_hands_xmas_01` | todas | `d 0` | não |
| Luvas Multiuso | `sniper_hands_01` | Sniper | `d 0` | sim |
| Luvas Padrão | `shared_hands_01` | todas | `d 0` | não |
| Luvas Protetoras | `shared_hands_02` | todas | `d 0` | sim |
| Luvas Warchief | `shared_hands_07` | todas | `d 0` | sim |
| (sem nome nos textos) | `engineer_hands_02` | Engenheiro | `d 0` | não |
| (sem nome nos textos) | `medic_hands_02` | Médico | `d 0` | não |
| (sem nome nos textos) | `shared_hands_01_test` | todas | `d 0` | não |
| (sem nome nos textos) | `sniper_hands_02` | Sniper | `d 0` | não |
| (sem nome nos textos) | `soldier_hands_02` | Fuzileiro | `d 0` | não |

### Calçados (21)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Botas de Natal | `shared_shoes_xmas_01` | todas | `d 0` | não |
| Calçados Anticlaymore | `engineer_shoes_01` | Engenheiro | `d 0` | sim |
| Calçados anticlaymore | `soldier_shoes_02` | todas | `e 90d` | sim |
| Calçados Crown | `shared_shoes_crown_01` | todas | `d 0` | não |
| Calçados Crown | `shared_shoes_crown_02` | todas | `e 7d` | sim |
| Calçados da II Guerra Mundial | `shared_shoes_ww2_01` | todas | `d 0` | não |
| Calçados de Corrida | `shared_shoes_04` | todas | `d 0` | sim |
| Calçados de Espião | `shared_shoes_07` | Sniper | `d 0` | sim |
| Calçados de Sapador | `sniper_shoes_01` | Fuzileiro | `d 0` | sim |
| Calçados Deslizantes | `shared_shoes_08` | todas | `e 90d` | sim |
| Calçados Leves | `shared_shoes_05` | todas | `e 90d` | sim |
| Calçados Padrão | `shared_shoes_01` | todas | `d 0` | não |
| Calçados Protetores | `shared_shoes_03` | todas | `d 0` | sim |
| Calçados Rápidos | `shared_shoes_02` | todas | `d 0` | sim |
| Calçados Silenciosos | `shared_shoes_06` | todas | `d 0` | sim |
| Calçados Warchief | `shared_shoes_09` | todas | `d 0` | sim |
| Calçados Warchief de Engenheiro | `engineer_shoes_03` | Engenheiro | `d 0` | não |
| Calçados Warchief de Fuzileiro | `soldier_shoes_03` | Fuzileiro | `d 0` | não |
| Calçados Warchief de Médico | `medic_shoes_03` | Médico | `d 0` | não |
| Calçados Warchief de Sniper | `sniper_shoes_03` | Sniper | `d 0` | não |
| Galochas | `medic_shoes_02` | Médico | `d 0` | sim |

### Traje (40)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| C.S.F. Engenheiro | `engineer_fbs_cf_01` | Engenheiro | `u 0` | não |
| C.S.F. Fuzileiro | `soldier_fbs_cf_01` | Fuzileiro | `u 0` | não |
| C.S.F. Médico | `medic_fbs_cf_01` | Médico | `u 0` | não |
| C.S.F. Sniper | `sniper_fbs_cf_01` | Sniper | `u 0` | não |
| Engenheira do Esquadrão "Widow Maker" | `f_engineer_fbs_04` | Engenheiro | `u 0` | sim |
| Engenheiro Esquadrão "Aurora" | `f_engineer_fbs_02` | Engenheiro | `u 0` | sim |
| Engenheiro Esquadrão "Dominação" | `f_engineer_fbs_03` | Engenheiro | `u 0` | sim |
| Engenheiro Esquadrão "Paragon" | `engineer_fbs_usf_01` | Engenheiro | `u 0` | não |
| Engenheiro Esquadrão "Ártico" | `engineer_fbs_wntr_01` | Engenheiro | `u 0` | não |
| Exotraje "AOS M2" de Engenheiro | `engineer_fbs_exo_01` | Engenheiro | `u 0` | sim |
| Exotraje "AOS M2" de Fuzileiro | `soldier_fbs_exo_01` | Fuzileiro | `u 0` | sim |
| Exotraje "AOS M2" de Médico | `medic_fbs_exo_01` | Médico | `u 0` | sim |
| Exotraje "AOS M2" de Sniper | `sniper_fbs_exo_01` | Sniper | `u 0` | sim |
| Fuzileira do Esquadrão "Widow Maker" | `f_soldier_fbs_04` | Fuzileiro | `u 0` | sim |
| Fuzileiro do Esquadrão "Ártico" | `soldier_fbs_wntr_01` | Fuzileiro | `u 0` | não |
| Fuzileiro Esquadrão "Aurora" | `f_soldier_fbs_02` | Fuzileiro | `u 0` | sim |
| Fuzileiro Esquadrão "Dominação" | `f_soldier_fbs_03` | Fuzileiro | `u 0` | sim |
| Fuzileiro Esquadrão "Paragon" | `soldier_fbs_usf_01` | Fuzileiro | `u 0` | não |
| Médica do Esquadrão "Widow Maker" | `f_medic_fbs_04` | Médico | `u 0` | sim |
| Médico Esquadrão "Aurora" | `f_medic_fbs_02` | Médico | `u 0` | sim |
| Médico Esquadrão "Dominação" | `f_medic_fbs_03` | Médico | `u 0` | sim |
| Médico Esquadrão "Paragon" | `medic_fbs_usf_01` | Médico | `u 0` | não |
| Médico Esquadrão "Ártico" | `medic_fbs_wntr_01` | Médico | `u 0` | não |
| Sniper do Esquadrão "Widow Maker" | `f_sniper_fbs_04` | Sniper | `u 0` | sim |
| Sniper Esquadrão "Aurora" | `f_sniper_fbs_02` | Sniper | `u 0` | sim |
| Sniper Esquadrão "Dominação" | `f_sniper_fbs_03` | Sniper | `u 0` | sim |
| Sniper Esquadrão "Paragon" | `sniper_fbs_usf_01` | Sniper | `u 0` | não |
| Sniper Esquadrão "Ártico" | `sniper_fbs_wntr_01` | Sniper | `u 0` | não |
| Traje de Resistência de Engenheiro | `engineer_fbs_23fb_01` | Engenheiro | `u 0` | não |
| Traje de Resistência de Fuzileiro | `soldier_fbs_23fb_01` | Fuzileiro | `u 0` | não |
| Traje de Resistência de Médico | `medic_fbs_23fb_01` | Médico | `u 0` | não |
| Traje de Resistência de Sniper | `sniper_fbs_23fb_01` | Sniper | `u 0` | não |
| Traje Especial do Engenheiro | `engineer_fbs_01` | Engenheiro | `u 0` | sim |
| Traje Especial do Engenheiro | `engineer_fbs_01_test` | Engenheiro | `u 0` | não |
| Traje Especial do Fuzileiro | `soldier_fbs_01` | Fuzileiro | `u 0` | sim |
| Traje Especial do Fuzileiro | `soldier_fbs_01_test` | Fuzileiro | `u 0` | não |
| Traje Especial do Médico | `medic_fbs_01` | Médico | `u 0` | sim |
| Traje Especial do Médico | `medic_fbs_01_test` | Médico | `u 0` | não |
| Traje Especial do Sniper | `sniper_fbs_01` | Sniper | `u 0` | sim |
| Traje Especial do Sniper | `sniper_fbs_01_test` | Sniper | `u 0` | não |

## Utilidades de classe e consumíveis

### Granada e explosivo (29)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Claymore de Natal | `claymoreexplosive05` | todas | `d 0` | não |
| Granada Anti-Ciborgue | `explosivegrenade01_hlw01` | todas | `d 0` | não |
| Granada Crywar | `explosivegrenade02` | todas | `d 0` | não |
| Granada de Fumaça | `smokegrenade` | todas | `e 90d` | sim |
| Granada de Fumaça | `smokegrenade_c` | todas | `q 5` | não |
| Granada de Fumaça Anti-Ciborgue | `smokegrenade_hlw01` | todas | `d 0` | não |
| Granada de Fumaça Anti-Ciborgue | `smokegrenade_hlw01_c` | todas | `q 5` | não |
| Granada de Fumaça do Campeão | `smokegrenade_bra01` | todas | `d 0` | não |
| Granada de Fumaça II | `smokegrenade02` | todas | `e 90d` | sim |
| Granada de Fumaça II | `smokegrenade02_c` | todas | `q 5` | não |
| Granada de Fumaça III | `smokegrenade03` | todas | `d 0` | não |
| Granada de Fumaça III | `smokegrenade03_c` | todas | `q 5` | não |
| Granada de Fumaça IV | `smokegrenade04` | todas | `d 0` | não |
| Granada de Fumaça IV | `smokegrenade04_c` | todas | `q 5` | não |
| Granada de Fumaça Verde | `smokegrenade01_md` | todas | `d 0` | não |
| Granada de Fumaça Verde | `smokegrenade01_md_c` | todas | `q 5` | não |
| Granada de Natal | `explosivegrenade_xmas_c` | todas | `q 5` | não |
| Granada de Nocaute | `explosivegrenade02_c` | todas | `q 5` | sim |
| Granada Defensiva | `explosivegrenade04` | todas | `d 0` | não |
| Granada Ofensiva | `explosivegrenade05` | todas | `d 0` | não |
| Item consumível de Auto teste | `explosivegrenade02_auto_test` | todas | `d 0` | não |
| Item de teste Consumível | `explosiveGrenade02_test_premium` | todas | `d 0` | não |
| Item de teste consumível | `explosivegrenade02_test` | todas | `d 0` | não |
| M26 | `explosivegrenade_tutorial` | todas | `d 0` | não |
| M84 | `flashbang` | todas | `e 90d` | sim |
| M84 II | `flashbang02` | todas | `d 0` | não |
| Mina Terrestre | `claymoreexplosive02` | Engenheiro | `d 0` | não |
| Mina Terrestre | `claymoreexplosive04` | Engenheiro | `d 0` | não |
| Mina Terrestre | `claymoreexplosive04_c` | Engenheiro, Sniper | `q 5` | sim |

### Pacote de munição (4)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Pacote Básico de Munição | `ap01` | Fuzileiro | `d 0` | não |
| Pacote de Munição da Infantaria | `ap03` | Fuzileiro | `e 7d` | sim |
| Pacote de Munição de Combate | `ap02` | Fuzileiro | `e 7d` | sim |
| Pacote de Munição de Natal | `ap01_xmas` | Fuzileiro | `d 0` | não |

### Medkit (4)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Medkit | `mk01` | Médico | `d 0` | não |
| Medkit de Natal | `mk01_xmas` | Médico | `d 0` | não |
| Medkit de Paramédico | `mk02` | Médico | `e 7d` | sim |
| Medkit do Cirurgião | `mk03` | Médico | `e 7d` | sim |

### Kit de colete (4)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Kit Básico de Proteção | `ak01` | Engenheiro | `d 0` | não |
| Kit de Colete Composto | `ak03` | Engenheiro | `e 7d` | sim |
| Kit de Colete Laminado | `ak02` | Engenheiro | `e 7d` | sim |
| Kit de Proteção de Natal | `ak01_xmas` | Engenheiro | `d 0` | não |

### Desfibrilador (3)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Desfibrilador Básico | `df01` | Médico | `d 0` | não |
| Desfibrilador da Ressurreição | `df02` | Médico | `e 7d` | sim |
| Desfibrilador Portátil | `df03` | Médico | `e 7d` | sim |

### Moeda de ressurreição (2)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Moeda de ressurreição | `coin_01` | todas | `q 5` | sim |
| Moeda de ressurreição | `coin_02` | todas | `q 5` | não |

### Acesso a missão (1)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Acesso para (Sobrevivência) | `mission_access_token_04` | todas | `q 5` | não |

## Loja

### Experiência e moedas (5)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Moeda "Crown" | `crown_money_item_01` | todas | `q 100` (o número é o valor em Crown) | não |
| MOEDA "GP" | `game_money_item_01` | todas | `q 1000` (o número é o valor em GP) | não |
| MOEDA "GP" | `game_money_item_test_01` | todas | `q 1000` (o número é o valor em GP) | não |
| MOEDA "WAR CASH" | `cry_money_item_01` | todas | não entregue (o emulador não tem tratamento para este tipo; o Cash não é entregue por item) | não |
| Pontos de Experiência | `exp_item_01` | todas | `q 1000` (o número é a experiência entregue) | não |

### Booster (13)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Booster de Bônus Permanente | `booster_bonus_04` | todas | `e 7d` | não |
| Booster de GP | `booster_01` | todas | `e 7d` | sim |
| Booster de PF | `booster_04` | todas | `e 7d` | sim |
| Booster de PF | `booster_07` | todas | `e 7d` | não |
| Booster de XP | `booster_03` | todas | `e 7d` | sim |
| Booster de XP | `booster_08` | todas | `e 7d` | não |
| Booster Premium (Bronze) | `booster_test_premium_03` | todas | `e 7d` | não |
| Booster Premium (Ouro) | `booster_test_premium_01` | todas | `e 7d` | não |
| Booster Premium (Prata) | `booster_test_premium_02` | todas | `e 7d` | não |
| Mega Booster 1 | `booster_02` | todas | `e 7d` | sim |
| Mega Booster 2 | `booster_05` | todas | `e 7d` | não |
| Super Mega Booster | `booster_06` | todas | `e 7d` | não |
| Super Mega Booster | `booster_11` | todas | `e 7d` | sim |

### Warbox (84)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Bonus Warbox 1 | `random_box_bonus_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 10 | `random_box_bonus_10` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 11 | `random_box_bonus_11` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 12 | `random_box_bonus_12` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 13 | `random_box_bonus_13` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 2 | `random_box_bonus_02` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 3 | `random_box_bonus_03` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 4 | `random_box_bonus_04` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 5 | `random_box_bonus_05` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 6 | `random_box_bonus_06` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 7 | `random_box_bonus_07` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 8 | `random_box_bonus_08` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bonus Warbox 9 | `random_box_bonus_09` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| BRONZE CASE | `warcase_zsd01_free_bronze_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bônus de Promoção para Experientes | `random_box_rank_02` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bônus de Promoção para Novatos | `random_box_rank_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bônus de Promoção para os Melhores | `random_box_rank_04` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Bônus de Promoção para Profissionais | `random_box_rank_03` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Caixa especial recompensa | `random_box_sm_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| ELITE BRONZE CASE | `warcase_zsd01_key_bronze_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| ELITE GOLD CASE | `warcase_zsd01_key_gold_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| ELITE SILVER CASE | `warcase_zsd01_key_silver_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| GOLD CASE | `warcase_zsd01_free_gold_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Recompensa Especial Cibernética (Difícil) | `random_box_zsd_03` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Recompensa Especial Cibernética (Fácil) | `random_box_zsd_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Recompensa Especial Cibernética (Normal) | `random_box_zsd_02` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Recompensa Especial da Missão Emboscada | `random_box_rw_02` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Recompensa Especial da Missão Maratona | `random_box_rw_04` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Recompensa Especial da Missão Ponta de Lança | `random_box_rw_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Recompensa Especial da Missão Ponta de Lança | `random_box_vc_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Recompensa Especial da Missão Ponta de Lança | `random_box_vc_02` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Recompensa Especial da Missão Ponta de Lança | `random_box_vc_03` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Recompensa Especial da Missão Zênite. | `random_box_rw_03` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| SILVER CASE | `warcase_zsd01_free_silver_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox AA-12 | `random_box_12` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox ACR | `random_box_08` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox ACR CQB | `random_box_28` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox AK-47 | `random_box_10` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox AS50 | `random_box_04` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox AWM | `random_box_14` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox AX-308 | `random_box_29` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox Crye Precision SIX12 | `random_box_24` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox Daewoo K7 | `random_box_16` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox de Bônus Diário | `random_box_daily_02` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox de Consumíveis | `random_box_17` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox de Crown | `random_box_daily_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox de Halloween | `random_box_hlw_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox de Halloween | `random_box_hlw_02` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox de Teste (ITEM COM EXPIRAÇÃO) | `random_box_test_02` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox de Teste (ITEM CONSUMÍVEL) | `random_box_test_03` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox de Teste (ITEM DURÁVEL) | `random_box_test_04` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox de Teste (ITEM PERMANENTE) | `random_box_test_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox de Teste (RECOMPENSA GARANTIDA) | `random_box_test_05` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox de Teste (RECOMPENSA GARANTIDA) | `random_box_test_06` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox de Teste (RESTRIÇÃO DE PATENTE) | `random_box_test_08` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox Desert Eagle | `random_box_05` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox DSA sa58 spr | `random_box_33` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox Fabarm S.A.T. 8 Pro | `random_box_34` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox FN SCAR | `random_box_02` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox Glock 18C | `random_box_20` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox Gold | `random_box_daily_03` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox H&K UMP | `random_box_09` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox KA-BAR Kukri | `random_box_19` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox Katana | `random_box_22` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox M249 Para | `random_box_30` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox M951S | `random_box_07` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox Machado Tático | `random_box_37` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox McMillan CS5 | `random_box_21` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox MG3 | `random_box_23` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox MK 14 EBR | `random_box_11` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox Mossberg 500 C | `random_box_18` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox MP 443 "Grach" | `random_box_26` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox Remington 870 RAS | `random_box_27` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox Saiga Bullpup | `random_box_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox SCAR-L PDW | `random_box_35` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox SIG Sauer P226 C | `random_box_32` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox Skorpion vz. 83 | `random_box_31` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox Tavor SMG | `random_box_03` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox Teste (ITEM NORMAL) | `random_box_test_07` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox Type 97 | `random_box_13` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | sim |
| Warbox USAS-12 | `random_box_06` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| Warbox XM8 Compact | `random_box_15` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| (sem nome nos textos) | `random_box_25` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |
| (sem nome nos textos) | `random_box_br_01` | todas | `u 0` (a caixa é aberta na hora e o jogador recebe os prêmios sorteados) | não |

### Pacote (24)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Pacote Aurora | `bundle_item_07` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| Pacote Boosters | `bundle_item_15` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | sim |
| Pacote C.S.F. | `bundle_item_09` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| Pacote Crown | `bundle_item_test_02` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| Pacote Dominação | `bundle_item_10` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| Pacote Engenheiro | `bundle_item_02` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | sim |
| Pacote EXO | `bundle_item_13` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | sim |
| Pacote Fuzileiro | `bundle_item_01` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | sim |
| Pacote Médico | `bundle_item_04` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | sim |
| Pacote Paragon | `bundle_item_11` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| Pacote Resistência | `bundle_item_06` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| Pacote Sniper | `bundle_item_03` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | sim |
| Pacote Sobrevivência | `bundle_item_05` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | sim |
| Pacote Teste | `bundle_item_test_01` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| Pacote Trajes Especiais | `bundle_item_08` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| Pacote Widow Maker | `bundle_item_14` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | sim |
| Pacote Ártico | `bundle_item_12` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| (sem nome nos textos) | `bundle_item_giveaway_01` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| (sem nome nos textos) | `bundle_item_giveaway_02` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| (sem nome nos textos) | `bundle_item_giveaway_03` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| (sem nome nos textos) | `bundle_item_giveaway_04` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| (sem nome nos textos) | `bundle_item_giveaway_05` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| (sem nome nos textos) | `bundle_item_giveaway_06` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |
| (sem nome nos textos) | `bundle_item_test_03` | todas | `u 0` (o pacote é aberto na hora e o jogador recebe tudo o que ele contém) | não |

### Conquista liberada por item (19)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| Bandeira Alemã | `achievement_unlock_item_05` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Argentina | `achievement_unlock_item_11` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Australiana | `achievement_unlock_item_09` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Brasileira | `achievement_unlock_item_13` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Britânica | `achievement_unlock_item_04` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Espanhola | `achievement_unlock_item_14` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Francesa | `achievement_unlock_item_02` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Italiana | `achievement_unlock_item_15` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Norte-Americana | `achievement_unlock_item_01` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Polonesa | `achievement_unlock_item_03` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Portuguesa | `achievement_unlock_item_12` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Sueca | `achievement_unlock_item_10` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Bandeira Turca | `achievement_unlock_item_06` | todas | `u 0` (libera a conquista ligada ao item) | sim |
| Reset de estatísticas do PvP | `meta_game_item_01` | todas | `u 0` (libera a conquista ligada ao item) | não |
| Reseta o K/D | `meta_game_item_02` | todas | `u 0` (libera a conquista ligada ao item) | não |
| Reseta o Vitória/Derrota | `meta_game_item_03` | todas | `u 0` (libera a conquista ligada ao item) | não |
| (sem nome nos textos) | `achievement_unlock_item_07` | todas | `u 0` (libera a conquista ligada ao item) | não |
| (sem nome nos textos) | `achievement_unlock_item_08` | todas | `u 0` (libera a conquista ligada ao item) | não |
| (sem nome nos textos) | `meta_game_item_test_01` | todas | `u 0` (libera a conquista ligada ao item) | não |

### Criação de clã (1)

| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |
|---|---|---|---|---|
| (sem nome nos textos) | `clan_creation_item_01` | todas | `q 1` | sim |

## Fora deste guia

Estes grupos existem nos dados do emulador, mas não são coisa de entregar por comando. Estão em `itens.csv`.

| Grupo | Itens | Por quê |
|---|---|---|
| Acessório de arma | 281 | miras, cabos e silenciadores; o jogo libera pela progressão do arsenal |
| Rosto do personagem | 23 | escolhido na criação do personagem |
| Emblema | 10 | uso interno do jogo |
| Visual de arma | 6 | itens de teste, sem nome nos textos |
| Contrato | 93 | aceito pela tela de contratos |
| Ficha de Warbox | 6 | o emulador conta a garantia por dentro, sem ficha |
| Chave de caixa | 4 | o emulador não tem tratamento para chave |
| Outros | 28 | peças internas do jogo |

## Conquistas

Para entregar: `/remote giveachievement apelido número`. Para achar o número sem sair do jogo:
`/remote findachievements texto`. São 433 conquistas.

| Número | Nome | Como se ganha no jogo |
|---|---|---|
| 10 | (sem nome nos textos) |  |
| 51 | Dano atômico | Causar 100.000 de dano aos inimigos |
| 52 | Termonuclear | Causar 1.000.000 de dano aos inimigos |
| 53 | Vinte megatons | Causar 20.000.000 de dano aos inimigos |
| 54 | Grande apostador | Atingir a 10ª patente |
| 55 | Subindo na Tabela | Atingir a 30ª patente |
| 56 | Caçador silencioso | Matar 100 inimigos no PvP usando arma com silenciador |
| 57 | Sussurro da morte | Matar 1.000 jogadores inimigos no PvP usando arma com silenciador |
| 58 | Boa colocação | Atingir a 60ª patente |
| 59 | Humilhador | Matar 100 inimigos com coronhada |
| 61 | Porta-bandeira | Carregar a ogiva para a sua base 100 vezes |
| 62 | Perseguidor da ogiva | Vencer 10 partidas no modo Capture |
| 63 | Iwo Jima | Vencer 100 partidas no modo Capture |
| 64 | Bandeirada neles | Matar 10 inimigos enquanto carrega a ogiva |
| 65 | Bandeirada e chicotada | Matar 100 inimigos enquanto carrega a ogiva |
| 66 | Sabotador | Plante a bomba e a faça explodir 100 vezes no modo PTB |
| 67 | Destruição total | Vencer 10 partidas no modo Destruction |
| 68 | Maratona da destruição | Vencer 100 partidas no modo Destruction |
| 69 | Último de pé | Vencer 50 partidas de FFA |
| 70 | Criador da carnificina | Vencer 250 partidas de FFA |
| 71 | Supercélula | Vencer 10 partidas no modo Storm |
| 72 | Furacão | Vencer 100 partidas no modo Storm |
| 73 | Jogador de equipe | Vencer 10 partidas de TDM |
| 74 | Juntos venceremos | Vencer 100 partidas de TDM |
| 75 | Detonador | Vencer 10 partidas de PTB |
| 76 | Pai de todas as bombas | Vencer 100 partidas de PTB |
| 77 | Campeão dos campeões | Ficar em 1º lugar na equipe vencedora 100 vezes no PVP |
| 78 | Mau e invisível | Atingir 100 eliminações por headshot com qualquer rifle sniper (PVP) |
| 79 | Operador | Matar 1.000 inimigos com arma corpo a corpo (PVP) |
| 80 | Só na cabeça | Headshot com ataque corpo a corpo 10 vezes |
| 81 | Serpente na vegetação | Matar 100 inimigos enquanto rasteja (PVP) |
| 82 | HaShayetet | Matar 10.000 inimigos com a Desert Eagle |
| 83 | Força Python Elite | Matar 10.000 inimigos com a COLT Python Elite |
| 84 | Kommando | Matar 10.000 inimigos com a H&K USP |
| 85 | Delta Force | Matar 10.000 inimigos com a pistola Calico M900 |
| 86 | Domínio da Browning High Power | Matar 10.000 inimigos com a Browning High Power |
| 87 | Confiança Austríaca | Matar 10.000 inimigos com a pistola Steyr M9A1 |
| 88 | GSG 9 | Matar 10.000 inimigos com a H&K MP7 |
| 89 | Microfanático | Matar 10.000 inimigos com a Mini Uzi |
| 90 | Seal Team Six | Matar 10.000 inimigos com a Kriss Super V |
| 91 | Spetsnaz | Matar 10.000 inimigos com a AK-9 SMG |
| 92 | Primeiro a entrar, último a sair | Matar 10.000 inimigos com a H&K G36C SMG |
| 93 | Acima da média | Ficar entre os 100 melhores no placar de líderes da missão no fim do dia |
| 94 | Superior | Ficar entre os 10 melhores no placar de líderes da missão no fim do dia |
| 95 | Rei da montanha | Ser o melhor no placar de líderes da missão no fim do dia |
| 100 | Blackjack | Matar 10.000 inimigos com a Jackhammer |
| 101 | Javali | Matar 10.000 inimigos com a Saiga |
| 102 | Cano fumegante | Matar 10.000 inimigos com a Vepr |
| 103 | Passageiro de escopeta | Matar 10.000 inimigos com a USAS-12 |
| 104 | Encouraçado | Matar 10.000 inimigos com a SPAS-12 |
| 106 | Ordem de Lenin | Matar 10.000 inimigos com a RPK |
| 107 | Xterminador | Matar 10.000 inimigos com a XM8 LMG |
| 108 | Maschinengewehrschutze | Matar 10.000 inimigos com a H&K MG36 |
| 109 | Mira certa | Matar 100 inimigos no modo de mira |
| 110 | Mirando para matar | Matar 1.000 inimigos no modo de mira |
| 111 | Caçador de tesouros | Coletar 100 Crowns |
| 112 | Glória coroada | Coletar 1.000 Crowns em Missões COOP |
| 113 | Acumulador | Coletar 10.000 Crowns |
| 114 | Ganância é bom | Obter $100.000 GP |
| 115 | Sacos de dinheiro | Obter $500.000 GP |
| 116 | Socorrista | Curar 10.000 HP dos companheiros de equipe no total |
| 117 | Médico de combate | Curar 100.000 HP dos companheiros de equipe no total |
| 118 | Cirurgião de campo | Curar 1.000.000 HP dos companheiros de equipe no total |
| 119 | Ponto de precisão | Matar 100 inimigos sem usar zoom com rifle sniper |
| 120 | Ataque cirúrgico | Matar 100 inimigos com o desfibrilador |
| 121 | Doutor Morte | Matar 500 inimigos com o desfibrilador |
| 122 | Desfibrilador mortal | Matar 10 inimigos com o desfibrilador |
| 123 | Respingo das células cinzentas | Realizar 50 Esmaga Crânios |
| 124 | Espremedor de cabeças | Realizar 500 Esmaga Crânios |
| 125 | Compressor craniano | Realizar 2.500 Esmaga Crânios |
| 129 | Fogo no buraco | Realizar 10 ações "Granadeiro" |
| 130 | Mestre da fragmentação | Realizar 100 ações "Granadeiro" |
| 131 | Boom Boom Boom | Realizar 1.000 ações "Granadeiro" |
| 132 | Experiência perto da morte | Realizar 10 headshots enquanto está incapacitado |
| 133 | Ferido, mas não morto | Realizar 50 headshots enquanto está incapacitado |
| 134 | Mais mortal quando ferido | Realizar 500 headshots enquanto está incapacitado |
| 135 | Olho de águia | Matar 500 inimigos sem usar zoom com rifle sniper |
| 136 | O nêmesis da Sniper | Matar 100 inimigos da classe sniper (PVP-COOP) |
| 137 | Comprador feliz | Desbloquear todos os itens de um fornecedor |
| 138 | Viciado em compras | Desbloquear todos os itens de 3 fornecedores |
| 139 | Destrua e Enterre | Matar 10 Artilheiros Blindados na dificuldade Fácil |
| 140 | Desvantagem de fogo | Matar 10 Artilheiros Blindados na dificuldade Normal |
| 141 | Destruidor da artilharia | Matar 10 Artilheiros Blindados na dificuldade Pro |
| 142 | Multieliminação | Matar 5 inimigos com uma única granada |
| 200 | Amigo na necessidade | Auxiliar um colega 10 vezes |
| 201 | Parceiros no crime | Auxiliar um colega 100 vezes |
| 202 | Dois é bom | Auxiliar um colega 1.000 vezes |
| 203 | Sociável | Adicionar 20 amigos |
| 204 | Clandestino | Matar 10.000 inimigos com a VSS Vintorez |
| 205 | Assassino alpino | Matar 10.000 inimigos com a Alpine |
| 206 | Câmbio final | Matar 10.000 inimigos com a AS50 |
| 207 | Domínio de H&K SL8 | Matar 10.000 inimigos com a H&K SL8 |
| 208 | Fuzileiro de longo alcance | Matar 10.000 inimigos com a Calico M951S |
| 209 | Soldado do século 21 | Matar 10.000 inimigos com a ACR SPR |
| 210 | Todo fuzileiro é naval | Matar 10.000 inimigos com a M4A1 |
| 211 | Cobra | Matar 10.000 inimigos com a Steyr AUG |
| 212 | Ferrão semiautomático | Matar 10.000 inimigos com a Calico M955A |
| 213 | De frente para o inimigo | Matar 50 inimigos com minas claymore |
| 214 | Emboscador engenhoso | Matar 200 inimigos com minas claymore |
| 215 | O destruidor | Matar 1.000 inimigos com minas claymore |
| 216 | Tiro deslizante | Matar 50 inimigos enquanto desliza (PVP) |
| 217 | Deslize proposital | Matar 500 inimigos enquanto desliza (PVP) |
| 218 | Deslizando e disparando | Matar 2.500 inimigos enquanto desliza (PVP) |
| 219 | Pontuador | Atinja 20 vezes o multiplicador 5X na missão Fácil |
| 220 | Multiplicador | Atinja 20 vezes o multiplicador 5X na missão Normal |
| 221 | Demasiadamente bem-sucedido | Atinja 20 vezes o multiplicador 5X na missão Pro |
| 222 | Franco-atirador | Matar 10 Artilheiros Blindados com o rifle sniper |
| 223 | Fura-nuvens | Matar 100 Artilheiros Blindados com o rifle sniper |
| 224 | Frenesi de Facas | Matar 5 Artilheiros Blindados com faca na dificuldade Fácil |
| 226 | Nada detém você | Matar 50 inimigos com escudo |
| 227 | Falange abatida | Matar 500 inimigos com escudo |
| 228 | Esquivador de balas | Terminar a missão sem morrer na dificuldade Fácil ou Iniciante |
| 229 | Alvo difícil | Terminar a missão sem morrer na dificuldade Normal |
| 230 | Implacável | Terminar a missão sem morrer na dificuldade Pro |
| 232 | Fácil é para covardes | Matar 5 Artilheiros Blindados com a Sapper Shovel na dificuldade Pro |
| 234 | Coronel dos fuzileiros navais | Matar 10.000 inimigos com a Beretta M9 |
| 235 | Exportação da Sibéria | Matar 10.000 inimigos com a AK-103 |
| 236 | Qualidade alemã | Matar 10.000 inimigos com a H&K G36K |
| 237 | Forças da Coreia | Matar 10.000 inimigos com a Daewoo K2 |
| 238 | Forças de Operações Especiais | Matar 10.000 inimigos com a FN SCAR-H |
| 239 | Combate avançado | Matar 10.000 inimigos com a ACR |
| 240 | Schutzenpanzer Puma | Matar 10.000 inimigos com a MG4 |
| 241 | Guarda costeira | Matar 10.000 inimigos com a M16A2 LMG |
| 242 | Ação rápida | Matar 10.000 inimigos com a Daewoo K5 |
| 243 | Clássico da Remington | Matar 10.000 inimigos com a Remington Model 870 |
| 244 | Domínio da Remington 870 CB | Matar 10.000 inimigos com a Remington 870 CB |
| 245 | Revólver | Matar 10.000 inimigos com a MC 255 12 |
| 246 | Domínio da Hawk Pump | Matar 10.000 inimigos com a Hawk Pump |
| 247 | Domínio da Kel-Tec Shotgun | Matar 10.000 inimigos com a Kel-Tec Shotgun |
| 248 | Domínio da H&K MP5 | Matar 10.000 inimigos com a H&K MP5 |
| 249 | Domínio da Calico M960A | Matar 10.000 inimigos com a Calico M960A |
| 250 | Perfurador de blindagem | Matar 10.000 inimigos com a FN P90 |
| 251 | Domínio da Tavor CTAR-21 | Matar 10.000 inimigos com a Tavor CTAR-21 |
| 252 | Mini AUG | Matar 10.000 inimigos com a AUG A3 9mm XS |
| 253 | Domínio da Daewoo K1 | Matar 10.000 inimigos com a Daewoo K1 |
| 254 | Domínio da M4 CQB | Matar 10.000 inimigos com a M4 CQB |
| 255 | Domínio da SVD | Matar 10.000 inimigos com a SVD |
| 256 | Sharpshooter | Matar 10.000 inimigos com a XM8 Sharpshooter |
| 257 | Intervenção | Matar 10.000 inimigos com a CheyTac M200 |
| 258 | Azul Marinho | Matar 10.000 inimigos com a Tavor STAR-21 |
| 259 | Forças de segurança suíças | Matar 10.000 inimigos com a SIG 550 |
| 260 | Domínio da M16 SPR Custom | Matar 10.000 inimigos com a M16 SPR Custom |
| 261 | Executor | Matar 10.000 inimigos com a Executor Knife |
| 262 | Domínio da Ultra Marine | Matar 10.000 inimigos com a Ultra Marine |
| 263 | Domínio da Army Knife | Matar 10.000 inimigos com a Army Knife |
| 264 | Coveiro | Matar 10.000 inimigos com a Sapper Shovel |
| 265 | Domínio da Claymore | Matar 10.000 inimigos com Claymores |
| 267 | Domínio da Granada | Matar 10.000 inimigos com granadas |
| 269 | Kushnapup | Matar 10.000 inimigos com a Saiga Bullpup |
| 270 | Oficial da lei | Matar 10.000 inimigos com a Benelli M4 |
| 271 | AK | Matar 10.000 inimigos com a AK-47 |
| 272 | Monte Tabor | Matar 10.000 inimigos com a Tavor TAR-21 |
| 273 | Fuzileiros reais tailandeses | Matar 10.000 inimigos com a H&K UMP |
| 274 | Saiga Bullpup Elite | Matar 5.000 inimigos com a Saiga Bullpup Crown |
| 278 | Desert Eagle Elite | Matar 5.000 inimigos com a Desert Eagle Crown |
| 280 | AS50 Elite | Matar 5.000 inimigos com a AS50 Crown |
| 281 | M240B Elite | Matar 5.000 inimigos com a M240B Crown |
| 283 | Tavor CTAR-21 Elite | Matar 5.000 inimigos com a Tavor CTAR-21 Crown |
| 284 | FN SCAR-H Elite | Matar 5.000 inimigos com a FN SCAR-H Crown |
| 287 | Forças Armadas Belgas | Matar 10.000 inimigos com a FN F2000 |
| 289 | Fusil d'Assaut | Matar 10.000 inimigos com a Famas F1 |
| 290 | Qing Buqiang Zu | Matar 10.000 inimigos com a Type 97 |
| 291 | Condições áridas | Matar 10.000 inimigos com a Galil AR |
| 292 | Kopaska | Matar 10.000 inimigos com a Daewoo K3 |
| 294 | Perfeição | Matar 10.000 inimigos com a Glock 18C |
| 296 | StreetSweeper | Matar 10.000 inimigos com a Cobray Striker |
| 297 | Do zero | Matar 10.000 inimigos com a Benelli Nova Tactical |
| 298 | Assalto automático | Matar 10.000 inimigos com a AA-12 |
| 299 | SIG compacta | Matar 10.000 inimigos com a SIG 552 |
| 300 | Cerco de Masada | Matar 10.000 inimigos com a ACR CQB |
| 301 | Combate ártico | Matar 10.000 inimigos com a AWM |
| 303 | Exército de Libertação Popular | Matar 10.000 inimigos com a QBU-88 |
| 307 | Morte Silenciosa | Matar 10.000 inimigos com a Daewoo K7 |
| 308 | Polícia Armada | Matar 10.000 inimigos com JS 9mm |
| 310 | Schweizer Armee | Matar 10.000 inimigos com a SIG 551 |
| 396 | O pesadelo antes do Natal | Matar 1000 inimigos com Armas de Natal |
| 398 | Boneco de Neve furioso | Matar 500 inimigos com a Faca de Gelo e Faca Doce |
| 400 | Assassino da Cidade | Matar 1.000 inimigos com armas City |
| 401 | Assassino da Selva | Matar 1.000 inimigos com armas Jungle |
| 403 | Zero Absoluto | Matar 1.000 inimigos com as armas de Camuflagem de EMBOSCADA |
| 411 | Derya Arms | Matar 10.000 inimigos com a Anakon |
| 412 | Assassino Compacto | Matar 10.000 inimigos com a XM8 Compact |
| 414 | Silencioso mas mortal | Matar 10.000 jogadores inimigos no PvP usando arma com silenciador |
| 415 | Tornado | Vencer 1.000 partidas no modo Storm |
| 416 | Comandante do regimento | Vencer 1.000 partidas no modo Team Deathmatch |
| 417 | Nomade Assassino | Vencer 1.000 partidas no modo Free For All |
| 418 | Alvo Comprometido | Matar 10.000 inimigos utilizando a mira |
| 419 | Supersônico | Atinja 500 vezes o multiplicador 5X na missão Fácil |
| 420 | Hipersônico | Atinja 500 vezes o multiplicador 5X na missão Normal |
| 421 | Ultrasônico | Atinja 500 vezes o multiplicador 5X na missão Pro |
| 422 | Rastreador Amador | Atinja 1.000 vezes o multiplicador 5X na missão Fácil |
| 423 | Rastreador | Atinja 1.000 vezes o multiplicador 5X na missão Normal |
| 424 | Rastreador Nato | Atinja 1.000 vezes o multiplicador 5X na missão Pro |
| 425 | Explosão Nuclear | Realizar 10.000 ações "Granadeiro" |
| 426 | Meatman | Realizar 50 ações "Açougueiro" |
| 427 | Cortador | Realizar 250 ações "Açougueiro" |
| 428 | Fatiador | Realizar 1.000 ações "Açougueiro" |
| 429 | Surpresa | Realizar 10 doublekills com Claymore |
| 430 | Generosidade do inimigo | Realizar 100 doublekills com Claymore |
| 431 | Mestre da emboscada | Realizar 1.000 doublekills com Claymore |
| 432 | Copo de vidro | Completar 10 missões sem morrer na dificuldade Fácil ou Iniciante |
| 433 | Equilibrista | Completar 10 missões sem morrer na dificuldade Normal |
| 434 | Contorcionista | Completar 10 missões sem morrer na dificuldade Pro |
| 435 | Fique vivo | Completar 100 missões sem morrer na dificuldade Fácil ou Iniciante |
| 436 | Sobreviva a qualquer custo | Completar 100 missões sem morrer na dificuldade Normal |
| 437 | Invulnerável | Completar 100 missões sem morrer na dificuldade Pro |
| 438 | Agente Disfarçado | Matar 1.000 inimigos enquanto carrega a ogiva |
| 439 | Persuasor | Matar 10.000 inimigos com a Mossberg 500 Custom |
| 440 | Rifle dos Sonhos | Matar 10.000 inimigos com Walther WA 2000 |
| 441 | Corte na Garganta | Execute 100 Headshots com ataque corpo a corpo no modo PvP |
| 442 | Espadachim | Execute 1.000 Headshots com ataque corpo a corpo no modo PvP |
| 443 | Armadura | Repare o colete dos companheiros em 10.000 pontos |
| 444 | Mais forte que aço | Repare o colete dos companheiros em 100.000 pontos |
| 445 | A prova de balas | Repare o colete dos companheiros em 1.000.000 pontos |
| 446 | Morte de Kukri | Matar 10.000 inimigos com o Kukri Machete |
| 447 | Perfeição | Matar 10.000 inimigos com a Glock 18C |
| 448 | Light fifty | Matar 10.000 inimigos com a Barrett M107 |
| 449 | Cativante | Vencer 1.000 partidas do modo Capture |
| 450 | Aniquilação Total | Vencer 1.000 partidas do modo Destruction |
| 451 | Explosivo perigoso | Vencer 1.000 partidas do modo Plant the Bomb |
| 452 | Acampamento negado | Matar 1.000 inimigos da classe Sniper (PvP-COOP) |
| 453 | Contágio | Matar 100 jogadores da classe médico |
| 454 | Caçando a Cruz Vermelha | Matar 1.000 jogadores da classe médico |
| 455 | Curto circuito | Matar 100 jogadores da classe engenheiro |
| 456 | Progresso técnico | Matar 1.000 jogadores da classe engenheiro |
| 457 | Desarmamento | Matar 100 jogadores da classe fuzileiro |
| 458 | Ameaça da infantaria | Matar 1.000 jogadores da classe fuzileiro |
| 459 | Como um relógio | Matar 10.000 inimigos com a B&T MP9 |
| 462 | Escopeta Tática Urbana | Matar 10.000 inimigos com a UTAS UTS-15 |
| 463 | Amo muito tudo isso | Matar 10.000 inimigos com a CS5 McMillan |
| 464 | Maestria com a PP-19 Bizon | Matar 10.000 inimigos com a PP-19 Bizon |
| 465 | A chave do comando | Matar 10.000 inimigos com a Franchi SPAS-15 |
| 466 | Militar Sci-Fi | Matar 10.000 inimigos com a XM8 |
| 467 | Apenas uma pistola | Matar 10.000 inimigos com a MPA10SST-X |
| 468 | Rotor Assassino | Matar 10.000 inimigos com a SRM 1216 |
| 469 | Samurai | Matar 10.000 inimigos com a Katana |
| 470 | Rajada de balas | Matar 10.000 inimigos com a Beretta M93R |
| 471 | Macchine Termo-Balistiche | Matar 10.000 inimigos com a Mateba Autorevolver |
| 472 | Retorno ao Castelo Wolfenstein | Matar 10.000 inimigos com a MG3 |
| 473 | Força Interior | Matar 10.000 inimigos com a AS "VAL" |
| 474 | Veneno do Escorpião | Matar 10.000 inimigos com a Skorpion vz. 83 |
| 475 | Pagamento de Carga | Matar 10.000 inimigos com a Barrett M98B |
| 476 | Um Punhado de Balas… | Matar 10.000 inimigos com a M249 Para |
| 477 | Exército da América | Matar 10.000 inimigos com a M1911A1 |
| 478 | Guerreiro Porco | Matar 10.000 inimigos utilizando a arma M60E4 |
| 479 | Pássaro malígno | Matar 10.000 inimigos utilizando a MP-433 Grach |
| 480 | Olho de Deus | Matar 10.000 inimigos com a AMP DSR-1 |
| 481 | É perfeita, modular, mortal ... | Matar 10.000 inimigos utilizando a Crye Precision SIX12 |
| 485 | Fidedigno | Mate 10.000 inimigos utilizando a SIG Sauer P226 |
| 486 | O Bom, o Mal e o Feio | Matar 10.000 inimigos com a Remington 870 RAS |
| 487 | Véspera de Halloween | Vença 10 partidas em Cemetery Farm |
| 488 | Gostosuras ou Travessuras! | Eliminar 500 inimigos utilizando as armas anti-ciborgues |
| 489 | Mais assutador que ex… | Eliminar 500 inimigos utilizando as armas anti-ciborgue ou armas corpo a corpo |
| 490 | Nevasca | Matar 1.000 inimigos com as armas de Camuflagem de PONTA DE LANÇA |
| 491 | Toque Gélido | Matar 1.000 inimigos com as armas de Camuflagem de Inverno |
| 492 | Indicativo "57" | Matar 10.000 inimigos com a FN Five Seven |
| 493 | Mestre de Type 97 Elite | Matar 5.000 inimigos com a Type 97 Elite |
| 494 | Mestre de Mossberg 500 custom Elite | Matar 5.000 inimigos com a Mossberg 500 custom Elite |
| 495 | Mestre de H&K UMP Elite | Matar 5.000 inimigos com a H&K UMP Elite |
| 496 | Mestre de MK14 EBR Elite | Matar 5.000 inimigos com a MK14 EBR Elite |
| 497 | Mestre de Glock 18c Elite | Matar 5.000 inimigos com a Glock 18c Elite |
| 498 | Irmão mais novo da Katana | Matar 10.000 inimigos com a S&W Survival Tanto Blade |
| 500 | Precisamos ir mais alto... | Complete a missão de Assassinato com a classe Fuzileiro |
| 501 | Cirurgia sem anestesia | Complete a missão de Assassinato com a classe Médico |
| 502 | Confie em mim, eu sou o Engenheiro! | Complete a missão de Assassinato com a classe Engenheiro |
| 503 | Consigo ver minha casa daqui! | Complete a missão de Assassinato com a classe Sniper |
| 504 | Rato de escritório | Matar 500 inimigos na missão de Assassinato |
| 505 | Serious Sam | Matar 2.500 inimigos na missão de Assassinato |
| 506 | Senhor da Escuridão | Matar 10.000 inimigos na missão de Assassinato |
| 507 | Caçador de Cabeças | Realizar 250 headshots na missão de Assassinato |
| 508 | Esmagador de Cérebros | Realizar 1.000 headshots na missão de Assassinato |
| 509 | Espalhador de miolos | Realizar 2.500 headshots na missão de Assassinato |
| 510 | Me dê um 5! | Complete 5 estágios de uma só vez na missão de Assassinato |
| 511 | Invulnerável | Complete 6 estágios de uma só vez na missão de Assassinato |
| 512 | Mais Alto | Complete 7 estágios de uma só vez na missão de Assassinato |
| 513 | Resident Evil | Complete 8 estágios de uma só vez na missão de Assassinato |
| 514 | Solucionador de Problemas | Complete 9 estágios de uma só vez na missão de Assassinato |
| 515 | Escravizador de escritório | Complete 10 estágios de uma só vez na missão de Assassinato |
| 516 | Arranhe o céu | Complete 11 estágios de uma só vez na missão de Assassinato |
| 517 | Uma dúzia | Complete 12 estágios de uma só vez na missão de Assassinato |
| 518 | Número da Sorte | Complete 13 estágios de uma só vez na missão de Assassinato |
| 519 | Rei do baile | Complete 14 estágios de uma só vez na missão de Assassinato |
| 520 | Hellraiser | Complete 15 estágios de uma só vez na missão de Assassinato |
| 521 | Festa de homens mortos | Complete 16 estágios de uma só vez na missão de Assassinato |
| 522 | Graduação | Complete 17 estágios de uma só vez na missão de Assassinato |
| 523 | A Colheita | Complete 18 estágios de uma só vez na missão de Assassinato |
| 524 | Sobrevivente | Complete 19 estágios de uma só vez na missão de Assassinato |
| 525 | Muito grande para o elevador | Matar o Artilheiro Blindado na missão de Assassinato |
| 526 | Envie mais tropas! | Matar o Artilheiro Blindado na missão de Assassinato 10 vezes |
| 527 | Ameaça à Oberon | Matar o Artilheiro Blindado na missão de Assassinato 25 vezes |
| 528 | 1º ano de Matança | Matar 100 inimigos com as Armas de Aniversário de 1 ano |
| 600 | Mate... Cara... Grande... | Elimine o chefe Ciborgue 10 vezes. |
| 601 | Vítima de Experimento | Elimine o chefe Ciborgue 50 vezes. |
| 602 | Ciborguedom | Elimine o chefe Ciborgue 100 vezes. |
| 603 | Eliminando problemas | Elimine 5 Ciborgues com uma granada 11 vezes. |
| 604 | Obliterar! | Elimine 5 Ciborgues com uma granada 33 vezes. |
| 605 | Aniquilação Total | Elimine 5 Ciborgues com uma granada 99 vezes. |
| 615 | Quebra-cabeças Cerebral | Realize 2.000 Headshots em Ciborgues inimigos. |
| 616 | Cura para enxaqueca | Realize 5.000 Headshots em Ciborgues inimigos. |
| 617 | Decapitação | Realize 10.000 Headshots em Ciborgues inimigos. |
| 618 | Valentão | Elimine 10.000 Ciborgues inimigos. |
| 619 | Monstro | Elimine 25.000 Ciborgues inimigos. |
| 620 | Besta | Elimine 50.000 Ciborgues inimigos. |
| 621 | Duro de Matar | Complete a missão Darkness no fácil sem morrer, 5 vezes. |
| 622 | Duro de Matar 2: A Vingança | Complete a missão Darkness no normal sem morrer, 5 vezes. |
| 623 | Yippie-Kai-Yay! | Complete a missão Darkness no difícil sem morrer, 5 vezes. |
| 624 | Engenheiro aprimorado | Complete a missão Darkness no modo difícil como Engenheiro 5 vezes. |
| 625 | Fuzileiro aprimorado | Complete a missão Darkness no modo difícil como Fuzileiro 5 vezes. |
| 626 | Médico aprimorado | Complete a missão Darkness no modo difícil como Médico 5 vezes. |
| 627 | Mais rápido que a Luz | Matar 10.000 inimigos com a DSA sa58 spr |
| 628 | Grande Chifre! Se é que você me entende | Matar 10.000 inimigos com a RHINO 60DS |
| 629 | Mestre da dor de cabeça | Realize 1.000 eliminações por headshot utilizando pistola em Ciborgues. |
| 630 | Moedor | Realize 1.500 eliminações corpo-a-corpo em Ciborgues. |
| 631 | Retalhador | Realize 3.000 eliminações corpo-a-corpo em Ciborgues. |
| 632 | Moedor de carne ensanguentado | Realize 7.000 eliminações corpo-a-corpo em Ciborgues. |
| 633 | Ascensão da precisão | Realize 1.000 prêmiações "Gold Wing". |
| 698 | Sniper aprimorado | Complete a missão Darkness no modo difícil como Sniper 5 vezes. |
| 700 | Arruaceiro da Cidade | Vencer 10 partidas TeamDeathmatch no mapa Downtown |
| 701 | Residente Local | Vencer 25 partidas TeamDeathmatch no mapa Downtown |
| 702 | Rei da Floresta Urbana | Vencer 50 partidas TeamDeathmatch no mapa Downtown |
| 703 | Trabalho Extra | Vencer 10 partidas Plant the Bomb no mapa Factory |
| 704 | Indústria pesada | Vencer 25 partidas Plant the Bomb no mapa Factory |
| 705 | Soberano da Indústria | Vencer 50 partidas Plant the Bomb no mapa Factory |
| 706 | Vá para casa | Vencer 10 partidas Destruction no mapa Lighthouse |
| 707 | Apague as luzes! | Vencer 25 partidas Destruction no mapa Lighthouse |
| 708 | A Luz Guia | Vencer 50 partidas Destruction no mapa Lighthouse |
| 709 | O trem não irá esperar | Vencer 10 partidas TeamDeathmatch no mapa Shuttle |
| 710 | Terminal para o Paraíso | Vencer 25 partidas TeamDeathmatch no mapa Shuttle |
| 711 | O trem não perdoa | Vencer 50 partidas TeamDeathmatch no mapa Shuttle |
| 712 | Melhor lugar no Palácio | Vencer 10 partidas Plant The Bomb no mapa Palace |
| 713 | Palácio dos meus sonhos | Vencer 25 partidas Plant The Bomb no mapa Palace |
| 714 | Se eu fosse um sultão… | Vencer 50 partidas Plant The Bomb no mapa Palace |
| 715 | Manter o dinheiro no banco é seguro? | Vencer 10 partidas Capture no mapa Deposit |
| 716 | Arrombe o cofre | Vencer 25 partidas Capture no mapa Deposit |
| 717 | Fazer um milhão | Vencer 50 partidas Capture no mapa Deposit |
| 750 | Barão de Downtown | Ficar em 1º lugar no mapa Downtown no TeamDeathmatch 25 vezes |
| 751 | Duque de Downtown | Ficar em 1º lugar no mapa Downtown no TeamDeathmatch 50 vezes |
| 752 | Rei de Downtown | Ficar em 1º lugar no mapa Downtown no TeamDeathmatch 100 vezes |
| 753 | Barão da Factory | Ficar em 1º lugar no mapa Factory no Plant the Bomb 25 vezes |
| 754 | Duque da Factory | Ficar em 1º lugar no mapa Factory no Plant the Bomb 50 vezes |
| 755 | Rei da Factory | Ficar em 1º lugar no mapa Factory no Plant the Bomb 100 vezes |
| 756 | Barão de Lighthouse | Ficar em 1º lugar no mapa Lighthouse no Destruction 25 vezes |
| 757 | Duque de Lighthouse | Ficar em 1º lugar no mapa Lighthouse no Destruction 50 vezes |
| 758 | Rei de Lighthouse | Ficar em 1º lugar no mapa Lighthouse no Destruction 100 vezes |
| 759 | Barão do Shuttle | Termine em 1º Lugar no mapa Shuttle no modo TeamDeathmatch 25 vezes |
| 760 | Duque do Shuttle | Termine em 1º Lugar no mapa Shuttle no modo TeamDeathmatch 50 vezes |
| 761 | Rei do Shuttle | Termine em 1º Lugar no mapa Shuttle no modo TeamDeathmatch 100 vezes |
| 762 | Barão do Palácio | Termine em 1º Lugar no mapa Palace no modo Plant the Bomb 25 vezes |
| 763 | Duque do Palácio | Termine em 1º Lugar no mapa Palace no modo Plant the Bomb 50 vezes |
| 764 | Rei do Palácio | Termine em 1º Lugar no mapa Palace no modo Plant the Bomb 100 vezes |
| 765 | Barão do Depósito | Termine em 1º Lugar no mapa Deposit no modo Capture 25 vezes |
| 766 | Duque do Depósito | Termine em 1º Lugar no mapa Deposit no modo Capture 50 vezes |
| 767 | Rei do Depósito | Termine em 1º Lugar no mapa Deposit no modo Capture 100 vezes |
| 800 | Batalha Aprimorada | Matar 10.000 inimigos com a MK 14 EBR |
| 801 | Estratégia Vitoriosa | Vencer 500 partidas no modo Domination |
| 802 | Algoritmo Dominador | Vencer 1500 partidas no modo Domination |
| 803 | O Segurança | Matar 500 inimigos em seu ponto estratégico |
| 804 | O Defensor | Matar 1000 inimigos em seu ponto estratégico |
| 805 | Guardião do Núcleo | Matar 5000 inimigos em seu ponto estratégico |
| 806 | Saqueador | Matar 500 oponentes no ponto estratégico inimigo |
| 807 | Grande Expropriador | Matar 1000 oponentes no ponto estratégico inimigo |
| 808 | Dominador Soberano | Matar 5000 oponentes no ponto estratégico inimigo |
| 809 | Um Ponto para todos governar | Domine 5.000 Pontos Estratégicos usando a classe Sniper |
| 810 | Sacura Core Captor | Domine 5.000 Pontos Estratégicos usando a classe Médico |
| 811 | Campo Minado | Domine 5.000 Pontos Estratégicos usando a classe Engenheiro |
| 812 | Quer mesmo viver para sempre? | Domine 5.000 Pontos Estratégicos usando a classe Fuzileiro |
| 813 | Submissão Inimiga | Vencer 100 partidas no modo Domination |
| 850 | Eliminações confirmadas | Obtenha 25 Dogtags no modo HUNT |
| 851 | Vou levar teu crânio de brinde | Obtenha 250 Dogtags no modo HUNT |
| 852 | O Colecionador de Ossos | Obtenha 2.500 Dogtags no modo HUNT |
| 857 | Esconda-se se for capaz... | Fique em 1º lugar no modo HUNT 10 vezes |
| 858 | Medo-vivo | Fique em 1º lugar no modo HUNT sem morrer |
| 859 | Espólio Triplo | Execute 500 triple-kills no modo HUNT |
| 901 | Frosty o Homem-Arma | Completar a missão Maratona como Fuzileiro |
| 902 | Você quer montar um boneco de neve? | Completar a missão Maratona como Engenheiro |
| 903 | Anjo de Neve | Completar a missão Maratona como Médico |
| 904 | Fogo e Gelo | Completar a missão Maratona como Sniper |
| 905 | Rodas de Treinamento | Completar a missão Ponta de Lança sem morrer |
| 906 | O show deve continuar! | Completar a missão Emboscada sem morrer |
| 907 | Sem recuar, sem se render! | Completar a missão Zênite sem morrer |
| 910 | Matador do Gelo | Matar 500 inimigos na missão da Cold Peak |
| 911 | Gelo e Bala | Matar 2.500 inimigos na missão da Cold Peak |
| 912 | Urso Polar | Matar 5.000 inimigos na missão da Cold Peak |
| 913 | Fogo e Gelo | Completar a missão Ponta de Lança como Fuzileiro |
| 914 | Você quer montar um boneco de neve? | Completar a missão Ponta de Lança como Médico |
| 915 | Anjo da Neve | Completar a missão Ponta de Lança como Engenheiro |
| 916 | Frosty o Homem-Arma | Completar a missão Ponta de Lança como Sniper |
| 917 | Pingo Gelo | Completar a missão EMBOSCADA como Fuzileiro |
| 918 | Você quer montar um boneco de neve? | Completar a missão EMBOSCADA como Médico |
| 919 | Anjo da Neve | Completar a missão EMBOSCADA como Engenheiro |
| 920 | Frosty o Homem-Arma | Completar a missão EMBOSCADA como Sniper |
| 921 | Missão Zênite - Fuzileiro | Completar a missão Zênite como Fuzileiro |
| 922 | Missão Zênite - Médico | Completar a missão Zênite como Médico |
| 923 | Missão Zênite - Engenheiro | Completar a missão Zênite como Engenheiro |
| 924 | Missão Zênite - Sniper | Completar a missão Zênite como Sniper |
| 1000 | Ouro e Poder | Realizar 999 eliminações com a AX308 Gold |
| 1008 | Explosão divertida | Matar 1.000 inimigos com a Bombinha de Natal |
| 1009 | Ha ha! Esta é a parte divertida! | Realizar 250 mortes de combate corpo a corpo no COOP utilizando a Bombinha de Natal |
| 1010 | Presentes para todos | Realizar 250 Headshots no PvP utilizando a Bombinha de Natal |
| 1012 | Mestre da Precisão ... | Matar 10.000 inimigos utilizando a AX308 |
| 1013 | Stormbringer | Matar 10.000 inimigos utilizando a Beretta Mx4 Storm |
| 1014 | Quanto mais úmido melhor! | Cause 100.500 de dano aos inimigos utilizando o Hidro-Desintegrador e a Espada Justiceira |
| 1015 | Você veio no bairro errado... | Realizar 10 ações de "Assassino Vingativo" utilizando a Desert Eagle Gold |
| 1016 | Sou melhor que Midas | Matar 10 inimigos no corpo a corpo utilizando a Desert Eagle Gold |
| 1017 | OURO REFINADO 999.9 | Realizar 999 mortes com a Desert Eagle Gold |
| 1018 | Desert Eagle Elite | Matar 5.000 inimigos com a versão Crown de Elite da Desert Eagle |
| 1019 | Vantagem instintiva | Matar 10.000 inimigos utilizando a SCAR-L PDW |
| 1020 | Prêmio digno | Realizar 999 eliminações com a FN SCAR PDW Gold |
| 1021 | Saiga Bullpup Elite | Matar 5.000 inimigos com a versão Crown de Elite da Saiga Bullpup |
| 1022 | FN SCAR-H Elite | Matar 5.000 inimigos com a versão Crown de Elite da FN SCAR-H |
| 1024 | Kriss super V Elite | Matar 5.000 inimigos com a versão Crown de Elite da Kriss super V |
| 1025 | AS50 Elite | Matar 5.000 inimigos com a versão Crown de Elite da AS50 |
| 1026 | Combate Modular | Matar 10.000 inimigos utilizando a Fabarm S.A.T. 8 Pro |
| 1027 | Venzel Dourado | Realizar 999 eliminações com a FABARM SAT 8 P.R.O Gold |
| 1029 | Cada tiro custa 999 dólares | Elimine 999 inimigos com a M249 Para Gold |
| 7502 | Campeão Global 3 | Matar 200 inimigos com Headshots utilizando a AWM de Campeão |
| 7503 | 2º ano de Matança | Matar 1.000 inimigos com as Armas de Aniversário de 2 anos |
| 7504 | Nóis na fita! | Fita - Staff Level Up |
| 7505 | Tamo junto! | Marca - Staff Level Up |
| 7506 | Soldado especial | Insígnia - Staff Level Up |
| 20000 | Bandeira Norte-Americana | Bandeira Norte-Americana |
| 20001 | Bandeira Francesa | Bandeira Francesa |
| 20002 | Bandeira Polonesa | Bandeira Polonesa |
| 20003 | Bandeira Britânica | Bandeira Britânica |
| 20004 | Bandeira Alemã | Bandeira Alemã |
| 20005 | Bandeira Turca | Bandeira Turca |
| 20008 | Bandeira Australiana | Bandeira Australiana |
| 20009 | Bandeira Sueca | Bandeira Sueca |
| 20010 | Bandeira Argentina | Bandeira Argentina |
| 20011 | Bandeira Portuguesa | Bandeira Portuguesa |
| 20012 | Bandeira Brasileira | Bandeira Brasileira |
| 20013 | Bandeira Espanhola | Bandeira Espanhola |
| 20014 | Bandeira Italiana | Bandeira Italiana |
