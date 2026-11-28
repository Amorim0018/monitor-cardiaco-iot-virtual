# Monitor cardíaco IoT — protótipo virtual A3

Projeto acadêmico de simulação digital. O ESP32 DevKit V1 virtual lê um potenciômetro como entrada fictícia de 40–140 BPM. LED e buzzer virtuais são acionados pela regra de demonstração (<50 ou >100 BPM) ou comandos MQTT. O MAX30102 permanece uma proposta de sensor para a montagem física futura, não foi simulado. Não há validação clínica.

## Execução no Wokwi
1. Abra https://wokwi.com/projects/new/esp32 e entre na sua conta, se necessário.
2. Substitua os conteúdos de `sketch.ino` e `diagram.json` pelos arquivos deste repositório.
3. No Library Manager adicione `PubSubClient` (também indicado em `libraries.txt`).
4. Troque `8f43c2d9` no prefixo `BASE` do código por identificador aleatório próprio. Use o mesmo prefixo no MQTTX. Não utilize dados pessoais ou médicos.
5. Inicie a simulação e abra o monitor serial. Aguarde a conexão ao broker EMQX. Se falhar, confira internet, endereço, biblioteca, logs e disponibilidade do broker. Ajuste o potenciômetro observando o valor publicado.
6. Salve o projeto e copie sua URL opcionalmente.

## Circuito virtual
| Componente | Ligações |
|---|---|
| Potenciômetro | VCC → 3V3, GND → GND, SIG → GPIO34 |
| LED | GPIO13 → resistor de 220 Ω → ânodo; cátodo → GND |
| Buzzer | GPIO14 → pino 2; pino 1 → GND |

Diagramas conceituais: [montagem](docs/montagem.png), [arquitetura](docs/arquitetura.png) e [fluxograma](docs/fluxograma.png). O arquivo JSON é a configuração da montagem virtual. Não é projeto elétrico físico validado.

## MQTT
ESP32: `broker.emqx.io:1883`, TCP sem TLS, rede `Wokwi-GUEST`, publicação QoS 0 a cada 2 s quando conectado. MQTTX Web: https://mqttx.app/web, protocolo `wss://`, host `broker.emqx.io`, porta `8084`, path `/mqtt`, MQTT 3.1.1, usuário e senha vazios. Broker público: não há isolamento ou confidencialidade; dados exclusivamente fictícios. Não usar Retain.

Com o prefixo de exemplo `a3/monitor-virtual/8f43c2d9` (substitua pelo seu):
- Assine `/telemetria` e `/estado` (acrescente os sufixos ao prefixo).
- Publique no tópico `/comando` texto simples `ON`, `OFF`, `AUTO`.
- Em AUTO, LED e buzzer ficam ativos fora de 50–100 BPM; ON liga e OFF desliga. Os comandos são apenas para a demonstração.
- Exemplo de JSON: `{"bpm_simulado":120,"alerta":1,"led":1,"buzzer":1,"modo":"AUTO","simulado":true,"t_sim_ms":12345}`. O tempo interno não deve ser subtraído de um relógio externo.

## Código
`setup()` inicializa entradas, saídas e rede; `loop()` lê ADC, aplica a regra, mantém a conexão e publica; `callback()` interpreta comandos; `updateOutputs()` atualiza as saídas; `publishState()` serializa e publica JSON. O firmware não foi compilado ou executado aqui: validar no Wokwi.

## Testes e dados
- `python tests/test_modelo.py` executa 11 testes do modelo lógico independente, não do firmware. Resultado registrado em `dados/testes_modelo_python.txt`.
- `dados/tempos_hipoteticos.csv` contém valores sintéticos, não medidos.
- `dados/medicoes_virtuais.csv` é um modelo vazio para preencher com tempos observados.
- `dados/A3_Medicoes_e_Checklist_Virtual.xlsx` contém dados hipotéticos, medições virtuais, testes funcionais e checklist.
- Para testar a implementação, registre mensagens e atuadores em execução. Veja [guia de entrega](docs/GUIA_ENTREGA.md). Adicione imagens reais do simulador em `docs/evidencias/` após os testes.

## Referências técnicas
- https://docs.wokwi.com/guides/esp32-wifi
- https://docs.wokwi.com/parts/wokwi-potentiometer
- https://docs.emqx.com/en/emqx-cloud/latest/connect_to_deployments/electron_sdk.html
- https://www.analog.com/en/products/max30102.html
