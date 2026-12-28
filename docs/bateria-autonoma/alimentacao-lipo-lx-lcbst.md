# Sorriso Etéreo V1.5 — Alimentação LiPo com LX-LCBST

**Segunda montagem · 22/11/2026 · DHDXS**

O segundo Raspberry Pi Pico RP2040 usa o firmware do Sorriso Etéreo e integra o sensor VL53L0X, nove LEDs amarelos com transistor de acionamento, o amplificador PAM8403 e o alto-falante. A primeira unidade continua funcional e serve de referência física.

Na bancada, a LiPo desconectada apresentou **aproximadamente 4,2 V**. Mais tarde, com a ponte T feita, a LiPo reconectada e o USB-C fora do módulo, o multímetro indicou **aproximadamente 5,0 V entre VO+ e VO−**. A leitura antecedeu a reconexão de VO+ ao Pico e ao PAM8403. Em seguida, ouviu-se áudio com o conjunto alimentado pela bateria. A tensão durante o áudio, o tempo de funcionamento e a resposta contínua dos nove LEDs e do sensor seguem em aberto. [Diário de bancada de 22/11/2026](../logs/2026-11-22-alimentacao-autonoma.md)

## Identificação do conjunto

| Item | Identificação | Alcance da evidência |
|---|---|---|
| Bateria | RONTEK LiPo 1S, 3,7 V nominais, 1500 mAh de capacidade declarada. Código comercial 36429 no anúncio. | O anúncio declara PCM. A STA também lista PCM para esse código e o catálogo relaciona PCM e NTC ao item 036429. Faltam a pinagem por cor e as especificações da proteção do pack instalado. |
| Chicote da bateria | Vermelho, preto e amarelo. | Vermelho e preto são os condutores usados na montagem. O amarelo está isolado. A hipótese é que pertença ao termistor NTC. |
| Módulo | LX-LCBST com porta USB-C para recarga, conversor elevador integrado e saída ajustável. Inscrições `B+`, `B−`, `VO+`, `VO−`, `IN+`, `IN−` e dois contatos `T`. | O ensaio usou a bateria em `B` e a saída em `VO`. Nenhum uso de `IN+`/`IN−` foi documentado. A revisão exata da placa está por identificar. |

Fontes para identificar o pack pelo código do anúncio. [Ficha comercial 36429 da STA](https://www.sta-eletronica.com.br/produtos/baterias-recarregaveis/baterias-de-litio/litio-polimero/litio-polimero-alta-descarga/37v-1500mah) · [Catálogo STA, linha 036429](https://www.sta-eletronica.com.br/resources/catalogo/catalogocompleto.pdf)

## Conexões da segunda montagem

| Origem | Destino | Função |
|---|---|---|
| LiPo, fio vermelho | LX-LCBST `B+` | Positivo do pack. |
| LiPo, fio preto | LX-LCBST `B−` | Negativo do pack. |
| LiPo, fio amarelo | Extremidade isolada individualmente | Sem conexão elétrica. Manter isolado até obter a pinagem. |
| LX-LCBST `VO+` | Pico `VSYS`, **pino físico 39** | Alimentação externa do Pico, com alvo de 5,0 V. |
| LX-LCBST `VO+` | PAM8403 `power+` | Alimentação do amplificador no mesmo ponto positivo. |
| LX-LCBST `VO−` | GND comum do circuito | Retorno das cargas, incluindo GND do Pico e `power−` do PAM8403. O pino físico 38 é um GND disponível no Pico. |
| Pico `3V3(OUT)`, **pino físico 36** | VL53L0X `VCC` | Alimentação do módulo sensor a partir da saída regulada do Pico. |
| VL53L0X `GND` | GND comum | Referência do sensor. |
| Alimentação dos nove LEDs | **Origem física pendente** | Rastrear o positivo do ramo até sua fonte antes de atribuir uma tensão ou testar o brilho máximo. |

Os módulos podem compartilhar a referência de alimentação. Um ponto comum atende a vários retornos, sem exigir um pino GND do Pico para cada placa. Respeitar a distinção entre `B−` no lado da bateria e `VO−` no lado das cargas. No PAM8403, o retorno de alimentação é `power−`. O alto-falante fica entre os dois terminais de saída do próprio canal. Aterrar `L−` ou `R−` pode danificar o amplificador. [Diodes Incorporated, circuito de aplicação do PAM8403](https://www.diodes.com/datasheet/download/PAM8403.pdf)

O Pico RP2040 admite **1,8 a 5,5 V em VSYS**. O alvo desta montagem é **5,0 V**. A posição do trimpot, por si só, não estabelece a tensão. **Não ligar VO+ a 3V3(OUT), não aplicar 9 V ao Pico e não exceder 5,5 V em VSYS.** Durante o ensaio autônomo, manter desconectados o USB do Pico e o USB-C do LX-LCBST. [Raspberry Pi Pico Datasheet, pinagem e seção 4.5](https://pip-assets.raspberrypi.com/categories/610-raspberry-pi-pico/documents/RP-008307-DS-2-pico-datasheet.pdf)

## Ponte T e proteção contra descarga

Na unidade ensaiada, os dois contatos marcados `T` receberam uma ponte de solda com a LiPo e as fontes externas desconectadas. A documentação consultada na montagem atribuía à ponte o desvio da proteção contra descarga do módulo, em uma configuração destinada a packs com proteção própria. Uma descrição comercial do LX-LCBST faz a mesma distinção entre variantes. O resultado observado se refere a esta unidade. [Descrição do LX-LCBST, seção de ligação da bateria](https://makershop.ie/Electronics/LX-LCBST?limit=100)

**Antes de repetir a ponte, verificar a revisão da placa, a função de T nessa revisão e a proteção efetiva do pack.** Com esses dados pendentes, suspender a etapa da ponte. Em bateria sem proteção própria compatível, não fechar T para tentar obter saída. O fio amarelo permanece isolado inclusive dos contatos T. O registro de áudio e a leitura de 5,0 V não verificam a atuação da proteção. Evitar ensaios de curto-circuito ou de descarga profunda para tentar confirmar o PCM.

## Procedimento de reprodução em bancada

Os passos abaixo orientam um novo ensaio. As únicas leituras históricas de tensão constam no diário.

1. **Identificar o pack.** Conferir código, polaridade, estado do invólucro, proteção e limites de carga e descarga. Manter o amarelo isolado. Se a célula estiver danificada ou estufada, interromper o ensaio.
2. **Ler as inscrições da placa.** Localizar os pares `B`, `VO`, `IN` e os dois contatos `T` na placa usada. Registrar a revisão ou uma foto legível dos dois lados.
3. **Preparar a soldagem.** Desconectar a LiPo, o USB-C do módulo, o USB do Pico e qualquer outra fonte. Se a montagem soldada não permitir isolar o pack com segurança, interromper o retrabalho. Preparar a fiação do lado da placa com a bateria separada. Os fios do pack continuam energizados quando soltos. Manusear um por vez, proteger os demais e manter o ferro afastado da bolsa e das abas da célula. Não soldar diretamente na célula. [Cuidados com os condutores da LiPo](https://apps.associatedelectrics.com/ateamapps/reedy_power/LiPo-warnings/index.html) · [Cuidados com a soldagem junto à célula](https://geyer-power.de/uploads/tx_userartikelbatteriestockfr/DYNAMIS-Lith-Polymer-LP723250_01.pdf)
4. **Conferir a configuração T.** Comparar a documentação da revisão com a especificação do PCM do pack. Resolver dúvidas sobre as proteções antes de interligar os contatos ou prosseguir com uma configuração que dependa da ponte.
5. **Executar a ponte somente quando aplicável e validada.** Com a placa desenergizada, unir apenas os dois contatos T identificados. Inspecionar a solda e verificar se atingiu alguma ilha vizinha antes de reconectar a bateria.
6. **Conectar a bateria ao chicote preparado.** Vermelho em `B+`, preto em `B−`, amarelo isolado. Manter as cargas e os dois cabos USB desconectados. Se a ligação precisar de ressoldagem, voltar ao passo 3.
7. **Medir a bateria no módulo.** Com o multímetro em tensão contínua (V DC), medir entre `B+` e `B−`. Anotar sinal, valor e condição do ensaio. Essa medição é distinta da leitura histórica feita diretamente no pack desconectado.
8. **Medir a saída antes de ligar o Pico ou o PAM8403.** Com apenas a bateria alimentando o módulo e as cargas ainda separadas, medir `VO+` em relação a `VO−`. Usar as ilhas metálicas acessíveis, com pontas firmes que não alcancem contatos adjacentes.
9. **Confirmar aproximadamente 5,0 V estáveis.** Conferir polaridade e repetir a leitura. Fazer qualquer ajuste necessário com as cargas desconectadas. Se o contato for intermitente ou a saída estiver fora do alvo, resolver isso antes de conectar o circuito.
10. **Desenergizar para conectar a saída.** Isolar a bateria, manter os cabos USB retirados e verificar que a saída ficou sem tensão. Conectar `VO+` a `VSYS` e a `power+` do PAM8403. Conectar `VO−` ao GND comum. Conferir fisicamente a alimentação dos LEDs antes de incluí-los no teste integrado.
11. **Energizar somente pela LiPo.** Reconectar a bateria com o USB do Pico e o USB-C do LX-LCBST fora. Registrar a partida. O controle de volume do PAM8403 não serve para isolar a alimentação do conjunto.
12. **Verificar cada subsistema e medir sob carga.** Observar a partida do Pico, aproximar e afastar um alvo do VL53L0X, conferir os nove LEDs individualmente e ouvir o alto-falante. Medir `VO+`/`VO−` em repouso e com LEDs e áudio ativos. Anotar brilho, volume, duração e eventuais quedas de tensão ou reinícios.
13. **Registrar funcionamento e recarga em ensaios identificados.** Anotar corrente no lado em que for medida, tempo de uso e motivo do encerramento. Para recarga, conferir previamente a tensão e a corrente de carga do módulo com as admitidas pelo pack. Registrar condições, término de carga e comportamento térmico. Avaliar o uso simultâneo e a recarga na caixa somente após verificar a compatibilidade para essas condições.

Usar os bornes **COM e V** para tensão. Medir continuidade apenas com o circuito desenergizado. Para medir corrente com multímetro, interromper o ramo sem energia, usar borne, fusível e escala adequados e inserir o instrumento **em série**. Em modo de corrente, nunca encostar as pontas diretamente entre os polos da LiPo ou da saída. [Fluke, medições de tensão, resistência e corrente](https://fluke.syncforce.com/efulfillment/13155-eng)

## Checklist de validação final

- [ ] Identificar a revisão do LX-LCBST e obter a descrição de T correspondente. Verificar a especificação exata do PCM e a pinagem do fio amarelo da bateria instalada.
- [ ] Rastrear e registrar a fonte do ramo dos LEDs, seus resistores, o transistor e o retorno. Organizar e isolar a fiação, deixando pontos de teste acessíveis.
- [ ] Demonstrar a partida do Pico e o funcionamento contínuo pela LiPo. Registrar duração, resposta do VL53L0X à aproximação e ao afastamento, brilho de cada um dos nove LEDs, áudio do PAM8403 no alto-falante e eventuais reinícios.
- [ ] Registrar VO em repouso, com LEDs acionados e com LEDs e áudio simultâneos. Identificar o menor e o maior valor efetivamente lidos em cada condição.
- [ ] Medir a corrente da bateria em repouso e em atividade. Cronometrar a autonomia com um perfil de uso descrito e um critério de parada compatível com o pack. A capacidade de 1500 mAh é nominal.
- [ ] Registrar a decisão sobre a chave geral e seu dimensionamento. A opção provisória é deixar o Pico energizado em repouso e usar o controle do PAM para o áudio.
- [ ] Validar o carregamento USB-C com a carga do projeto desconectada. Verificar se esta revisão admite alimentar o circuito durante a recarga e como isso afeta o término de carga. Validar as condições térmicas e mecânicas dentro da caixa antes de adotar a recarga nessa posição.

## Atualização de 22/11/2026 — pontos de medição da segunda montagem

Usar o multímetro em V DC. A tabela identifica onde colocar as pontas ao repetir o ensaio. As duas leituras de 22/11 e suas condições estão no [diário de bancada](../logs/2026-11-22-alimentacao-autonoma.md).

| Trecho a verificar | Ponta vermelha | Ponta preta | Condição do teste |
|---|---|---|---|
| Tensão que chega ao LX-LCBST | `B+` | `B−` | LiPo conectada ao módulo, USB retirado. A leitura histórica de 4,2 V foi feita diretamente no pack desconectado. |
| Ajuste da saída do conversor | `VO+` | `VO−` | Somente LiPo, antes de conectar as cargas. Confirmar polaridade e cerca de 5,0 V estáveis. |
| Saída durante o funcionamento | `VO+` | `VO−` | Somente LiPo. Anotar VO em repouso e durante o acionamento dos LEDs e do áudio. |
| Tensão que chega ao Pico | `VSYS` (pino 39) | GND do próprio Pico | Repetir no mesmo estado de carga usado para medir VO. |
| Tensão que chega ao amplificador | `power+` do PAM8403 | `power−` do PAM8403 | Medir durante a reprodução e anotar o volume. Usar os terminais de alimentação do PAM. |

Para identificar o positivo dos nove LEDs, retirar a LiPo e os dois cabos USB, confirmar ausência de tensão e seguir a fiação do ramo até sua origem. Registrar o ponto físico encontrado antes de lhe atribuir uma tensão.
