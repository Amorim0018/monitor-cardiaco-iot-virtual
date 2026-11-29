# Sistema de Monitoramento Cardíaco IoT — Simulação Digital

Projeto acadêmico A3 da Faculdade de Computação e Informática da Universidade Presbiteriana Mackenzie. Relacionado ao ODS 3 — Saúde e Bem-Estar. Protótipo exclusivamente educacional, sem validação clínica.

## Acesso

- [Simulação Wokwi](https://wokwi.com/projects/482044589672558593)
- [Vídeo-demonstrativo](https://youtu.be/Qrh6y7HJkG8)
- [Repositório GitHub](https://github.com/Amorim0018/monitor-cardiaco-iot-virtual)

## Hardware virtual e montagem

| Componente | Função / conexão |
|---|---|
| ESP32 DevKit V1 | Processamento e Wi-Fi |
| Potenciômetro | VCC 3V3, GND, SIG GPIO34; entrada fictícia de 40 a 140 BPM |
| LED vermelho + resistor 220 Ω | GPIO13 → resistor → ânodo; cátodo → GND |
| Buzzer virtual | GPIO14 → pino 2, pino 1 → GND |
| MAX30102 | Previsto para futura implementação física; não simulado opticamente |

![Montagem virtual corrigida em execução](docs/montagem_execucao.png)

Veja também [esquema de ligações](docs/montagem.png), [arquitetura](docs/arquitetura.png) e [fluxograma](docs/fluxograma.png). A montagem é exclusivamente virtual.

## Software e protocolo

Firmware C++ em `sketch.ino`, circuito em `diagram.json` e dependência `PubSubClient` em `libraries.txt`. `setup()` inicializa saídas, ADC, Wi-Fi e MQTT; `loop()` atualiza a entrada e os atuadores, gerencia reconexão e publica telemetria a cada 2 s de tempo simulado; `callback()` interpreta comandos e publica confirmação. `updateOutputs()` altera o LED e o estado do buzzer; `publishState()` publica JSON. A correção do compilador utiliza `publishState(statusTopic.c_str())`.

No modo AUTO, valores fictícios abaixo de 50 ou acima de 100 BPM acionam os atuadores. ON e OFF forçam os estados; AUTO retorna ao controle automático. Esses limiares são didáticos.

| Configuração | Valor |
|---|---|
| Wi-Fi | Wokwi-GUEST |
| Broker | broker.emqx.io |
| ESP32 | TCP 1883, sem TLS |
| MQTTX Web | WSS 8084, caminho /mqtt |
| MQTT | 3.1.1; QoS 0; retain desativado |

Prefixo da demonstração: `a3/monitor-virtual/8f43c2d9`. Ao reproduzir, escolha um prefixo aleatório exclusivo na variável `BASE` e use-o em todos os tópicos do MQTTX. Broker público: apenas dados fictícios, sem dados pessoais ou de saúde.

| Tópico (sufixo) | Direção | Conteúdo |
|---|---|---|
| `/telemetria` | ESP32 → MQTTX | JSON periódico |
| `/comando` | MQTTX → ESP32 | Plaintext ON, OFF ou AUTO |
| `/estado` | ESP32 → MQTTX | JSON de confirmação |

O JSON contém `bpm_simulado`, `alerta`, `led`, `buzzer`, `modo`, `simulado` e `t_sim_ms`. O último campo é o relógio interno, não latência.

## Como executar

1. Abra o link do Wokwi acima ou crie um projeto ESP32 e importe os três arquivos da raiz.
2. Adicione PubSubClient no Library Manager, se necessário. Use um prefixo exclusivo.
3. Inicie a simulação, abra o monitor serial e aguarde conexão ao EMQX.
4. Abra https://mqttx.app/web, crie conexão WSS ao broker na porta 8084, caminho /mqtt, versão 3.1.1 e sem credenciais.
5. Assine `/telemetria` e `/estado` com o prefixo escolhido. Gire o potenciômetro para testar AUTO.
6. Publique ON, OFF e AUTO em `/comando`, em Plaintext e sem Retain. Observe o LED e os estados publicados.

## Resultados observados (29/11/2026)

| Teste | BPM fictício | Modo | LED | Buzzer (estado lógico) |
|---|---:|---|---|---|
| 1 | 57 | AUTO | 0 | 0 |
| 2 | 90 | AUTO | 0 | 0 |
| 3 | 117 | AUTO | 1 | 1 |
| 4 | 68 | AUTO | 0 | 0 |
| 5 | 75 | ON | 1 | 1 |
| 6 | 75 | OFF | 0 | 0 |
| 7 | 75 | AUTO | 0 | 0 |

- Retorno MQTT: ON 1.438 ms, OFF 1.206 ms, AUTO 1.151 ms; média 1.265 ms (três comandos).
- Cadência interna de telemetria: 2.015, 2.015, 2.019 e 2.015 ms; média 2.016 ms (quatro intervalos).
- São tempos calculados dos horários mostrados nas capturas, não latências isoladas de cada componente. As 12 latências individuais exigidas não estão disponíveis. O buzzer foi verificado pelo estado lógico, não pela prova acústica das imagens.
- O modelo Python independente também verificou 11 cenários; não é teste do firmware.

[Evidências](docs/evidencias/README.md) · [Planilha](dados/A3_Resultados_Finais.xlsx) · [Dados](dados/) · [Teste de lógica](tests/test_modelo.py)

![Tempos de retorno](docs/grafico_retorno_mqtt.png)

![Intervalos de publicação](docs/grafico_intervalos.png)

## Limitações e trabalhos futuros

Não houve implementação física nem validação clínica. O sensor MAX30102 é apenas proposto. A avaliação da simulação e a aceitação da substituição do hardware físico dependem do professor. Futuras etapas incluem medição individual, avaliação acústica, validação física e segurança com autenticação e TLS de ponta a ponta.
