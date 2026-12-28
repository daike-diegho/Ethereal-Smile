# 22/11/2026 — Áudio com alimentação exclusiva pela LiPo

**Sorriso Etéreo · Segunda montagem / V1.5 · DHDXS**

**Resultado observado.** Com a LiPo ligada ao LX-LCBST, a ponte T fechada e os cabos USB desconectados, ouviu-se áudio no conjunto. A leitura de aproximadamente 5,0 V ocorreu **antes** de religar a saída ao Pico e ao PAM8403. A tensão enquanto o som tocava continua por medir.

## Sequência da bancada

| Ordem | Condição ou intervenção relatada | Resultado registrado |
|---|---|---|
| 1 | A primeira unidade permaneceu montada como referência. A segunda usou outro Pico RP2040 e os subsistemas do Sorriso Etéreo. | A unidade de referência continuou funcional. Os ensaios de alimentação dizem respeito à segunda montagem. |
| 2 | Tentativa com bateria alcalina de 9 V e MP1584EN ajustável. | O trimpot era difícil de regular com as ferramentas disponíveis. Houve leituras inconsistentes e falhas no funcionamento autônomo. Essa arquitetura foi abandonada nesta unidade. |
| 3 | A segunda montagem passou a usar a RONTEK 1S e o LX-LCBST. No primeiro teste, o USB-C estava ligado ao módulo. | O circuito funcionava com o cabo conectado e parava quando ele era retirado. |
| 4 | A LiPo foi desconectada do módulo e medida diretamente entre seus condutores de alimentação. | Aproximadamente **4,2 V** no pack desconectado. Sem teste de corrente nessa medição. |
| 5 | Foram identificados os dois contatos T. O anúncio da bateria declarava PCM próprio e a documentação consultada associava T ao desvio da proteção contra descarga do módulo. | Foi feita uma ponte de solda entre os contatos T com a LiPo e as fontes externas desconectadas. A sessão também incluiu ressoldagem das conexões da bateria ao módulo. |
| 6 | A LiPo foi reconectada. Com o USB-C desconectado e antes de religar VO+ ao Pico e ao PAM8403, mediu-se a saída do LX-LCBST. | Aproximadamente **5,0 V entre VO+ e VO−**. O estado do ramo dos LEDs nessa leitura não foi registrado. |
| 7 | VO+ foi religado ao VSYS do Pico e ao `power+` do PAM8403. O conjunto ficou somente na LiPo, sem o USB-C do módulo e sem o USB do computador. | Houve sinais de funcionamento, incluindo **áudio audível**. O relato não traz duração, tensão sob carga ou contagem de reinícios. |

## Evidências e limites

| Natureza | Fato registrado em 22/11 | O que segue pendente |
|---|---|---|
| **Medição de tensão** | Aproximadamente 4,2 V diretamente na LiPo desconectada. | Corrente que ela forneceu sob carga, capacidade efetiva e autonomia no conjunto. |
| **Medição de tensão** | Aproximadamente 5,0 V em VO após a ponte T, pela bateria, antes de reconectar Pico e PAM. | Estabilidade ao longo do tempo e tensão em VO quando os LEDs e o áudio são acionados. |
| **Verificação de continuidade** | Foi observada continuidade entre pontos de GND do circuito. | Os pares exatos e valores em ohms não constam do relato. O trajeto de alimentação dos LEDs ainda precisa ser identificado. |
| **Observação funcional** | Áudio ouvido com a alimentação exclusivamente pela LiPo. | Resposta contínua do Pico, VL53L0X, nove LEDs, PAM8403 e alto-falante no mesmo ensaio cronometrado. |
| **Documentação comercial** | O anúncio identifica a bateria como RONTEK 36429, 3,7 V, 1500 mAh, com PCM. A STA também relaciona PCM e NTC ao item 036429. | Especificações do PCM e pinagem que identifique o fio amarelo da unidade instalada. [Catálogo STA](https://www.sta-eletronica.com.br/resources/catalogo/catalogocompleto.pdf) |

**Hipóteses.** A ponte T foi a principal alteração associada ao aparecimento dos 5,0 V e ao funcionamento sem cabo. A sessão incluiu ressoldagem e reconexões, sem comparação controlada que isolasse a contribuição da ponte. A outra hipótese é que o fio amarelo corresponda ao termistor NTC mencionado no catálogo. O fio permaneceu isolado.

## Diagnóstico e lições de bancada

| Problema encontrado | Como proceder em novo ensaio |
|---|---|
| Trimpot muito pequeno no MP1584EN. Forçar o ajuste poderia danificá-lo, e uma saída mal regulada poderia aplicar sobretensão ao Pico. | Conservar esse episódio no histórico dos 9 V. Conferir qualquer conversor ajustável com as cargas separadas antes de alimentar VSYS. |
| Pontas escorregavam nas ilhas de solda. Leituras inconsistentes e indicação de sobre-escala foram difíceis de distinguir de um valor numérico. | Selecionar V DC e faixa adequada, estabilizar as pontas e repetir. Interpretar a indicação de sobre-escala segundo o manual do multímetro. Registrar somente leituras legíveis com unidade e polaridade. |
| Acesso difícil aos pontos de teste da bateria. | Usar as regiões metálicas de solda já acessíveis. Isolar individualmente as pontas livres do chicote. Não deixar fio da LiPo permanentemente desencapado para medir. |
| Dúvida sobre a necessidade de um GND do Pico por módulo. | Os retornos de alimentação podem compartilhar GND. Com bateria e USB desconectados, identificar os pontos por continuidade. No PAM, distinguir `power−` dos terminais de saída do alto-falante. |
| O circuito funcionou com o USB-C do módulo conectado. | Registrar separadamente os estados dos dois cabos. O funcionamento com USB-C também deixa em aberto o término da recarga. Para demonstrar operação autônoma, retirar tanto o USB-C do LX-LCBST quanto o USB do Pico e observar o circuito pela LiPo. |
| Terceiro condutor sem pinagem confirmada. | Manter o amarelo isolado. Não o ligar ao negativo por tentativa. Solicitar ou localizar a pinagem específica do pack antes de utilizá-lo. |
| Ponte T altera a proteção elétrica. | Verificar a finalidade de T na revisão física e a proteção própria do pack antes de repetir. Um teste funcional bem-sucedido não determina o limiar de corte do PCM. |

## Próximo registro experimental

Preencher uma linha por condição. Os traços indicam campos em aberto. Identificar o lado da medição de corrente, pois a entrada da bateria e a saída elevada de 5 V são pontos diferentes.

| Condição a ensaiar | B+ / B− (V) | VO+ / VO−, mín. a máx. (V) | Corrente da bateria (mA) | Duração | Observações a anotar |
|---|---|---|---|---|---|
| Partida e repouso, somente LiPo | — | — | — | — | Partida do Pico, volume do PAM, LEDs em repouso, reinícios. |
| Aproximar e afastar o alvo, somente LiPo | — | — | — | — | Resposta do VL53L0X, acionamento e brilho de cada LED. |
| LEDs e áudio simultâneos, somente LiPo | — | — | — | — | Brilho, volume, tensão durante a reprodução, interrupções de som e reinícios. |
| Autonomia com perfil de uso descrito | — | — | — | — | Condição inicial, períodos de repouso e acionamento, critério de parada e tempo decorrido. |
| Recarga USB-C, inicialmente com o circuito consumidor desconectado | — | — | — | — | Corrente de carga e sentido, término da recarga, aquecimento e posição do pack. Identificar em separado qualquer ensaio posterior dentro da caixa ou com uso simultâneo. |

O mapa de conexões, as condições para a ponte T, as precauções e o checklist completo estão no [guia de alimentação LiPo](../bateria-autonoma/alimentacao-lipo-lx-lcbst.md).

## Atualização de 22/11/2026 — ficha de observação dos subsistemas

No próximo ensaio, alimentar o conjunto somente pela LiPo, com o USB do Pico e o USB-C do LX-LCBST retirados. Anotar os horários de início e fim e a posição física do primeiro LED usado na contagem.

| Subsistema | Evidência disponível em 22/11 | Preencher no próximo ensaio |
|---|---|---|
| VL53L0X | O relato identifica a alimentação do sensor pelo Pico. A resposta contínua à proximidade segue pendente. | Resposta ao aproximar o alvo ______. Resposta ao afastá-lo ______. |
| Nove LEDs amarelos | Alimentação definitiva e funcionamento contínuo de cada LED pela LiPo pendentes. | Primeiro LED na contagem ______. Quais acenderam e variaram o brilho ______. Quais falharam ______. |
| PAM8403 e alto-falante | Áudio ouvido pela LiPo após a reconexão de VO+. | Volume ______. Duração do áudio ______. Interrupções ______. |
| Pico e alimentação | Os cerca de 5,0 V em VO foram lidos antes da reconexão do Pico e do PAM8403. | Intervalo observado ______. VO durante a reprodução ______ V. Reinicializações observadas ______. |

Guardar os novos resultados com a data do ensaio. Um campo em branco indica ausência de registro. Usar zero apenas quando a grandeza tiver sido medida ou o evento tiver sido contado durante um intervalo identificado.
