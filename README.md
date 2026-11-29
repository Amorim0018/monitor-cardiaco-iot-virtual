# \# Sistema de Monitoramento Cardíaco IoT — Simulação Digital

# 

# \## Sobre o projeto

# 

# Projeto acadêmico desenvolvido para a atividade A3 da Faculdade de Computação e Informática da Universidade Presbiteriana Mackenzie.

# 

# O projeto apresenta um sistema de monitoramento cardíaco baseado em Internet das Coisas (IoT), utilizando um ESP32 virtual para processamento de valores fictícios de frequência cardíaca, acionamento de alertas e comunicação remota por meio do protocolo MQTT.

# 

# A proposta está relacionada ao Objetivo de Desenvolvimento Sustentável 3 (ODS 3) — Saúde e Bem-Estar.

# 

# \## Objetivo

# 

# Desenvolver um protótipo virtual capaz de representar valores de frequência cardíaca, acionar mecanismos de alerta e realizar monitoramento e controle remoto pela internet.

# 

# \## Tecnologias utilizadas

# 

# \- ESP32 DevKit V1

# \- Wokwi

# \- Arduino e C++

# \- PubSubClient

# \- Protocolo MQTT

# \- Broker EMQX

# \- MQTTX Web

# \- Microsoft Excel

# 

# \## Componentes

# 

# | Componente | Função |

# |---|---|

# | ESP32 DevKit V1 | Processamento e comunicação Wi-Fi |

# | Potenciômetro | Geração de valores fictícios de BPM |

# | LED vermelho | Alerta visual |

# | Buzzer | Alerta sonoro |

# | Resistor de 220 ohms | Limitação de corrente do LED |

# | MAX30102 | Sensor previsto para uma futura implementação física |

# 

# \## Funcionamento

# 

# O potenciômetro virtual representa valores fictícios de frequência cardíaca entre 40 e 140 BPM.

# 

# O sistema utiliza uma faixa didática de operação entre 50 e 100 BPM.

# 

# \- Abaixo de 50 BPM: alerta ativado.

# \- Entre 50 e 100 BPM: alerta desativado.

# \- Acima de 100 BPM: alerta ativado.

# 

# Os dados são publicados por meio do protocolo MQTT no formato JSON.

# 

# \## Comunicação MQTT

# 

# Broker: broker.emqx.io

# 

# Porta TCP do ESP32: 1883

# 

# Porta WebSocket segura do MQTTX: 8084

# 

# Protocolo: MQTT 3.1.1

# 

# Path WebSocket: /mqtt

# 

# \### Tópicos

# 

# \- a3/monitor-virtual/8f43c2d9/telemetria

# \- a3/monitor-virtual/8f43c2d9/estado

# \- a3/monitor-virtual/8f43c2d9/comando

# 

# Os tópicos devem corresponder à variável BASE definida no firmware. Recomenda-se utilizar um identificador exclusivo para cada reprodução.

# 

# \### Comandos remotos

# 

# | Comando | Função |

# |---|---|

# | ON | Ativa os atuadores |

# | OFF | Desativa os atuadores |

# | AUTO | Retorna ao funcionamento automático |

# 

# Os comandos devem ser enviados no formato Plaintext, com QoS 0 e Retain desativado.

# 

# \## Como executar o projeto

# 

# 1\. Acesse https://wokwi.com/projects/new/esp32.

# 2\. Copie o conteúdo do arquivo sketch.ino.

# 3\. Copie o conteúdo do arquivo diagram.json.

# 4\. Adicione a biblioteca PubSubClient.

# 5\. Inicie a simulação.

# 6\. Acesse https://mqttx.app/web.

# 7\. Configure a conexão com o broker EMQX.

# 8\. Realize a assinatura dos tópicos de telemetria e estado.

# 9\. Altere o potenciômetro e observe os resultados.

# 10\. Teste os comandos ON, OFF e AUTO.

# 

# \## Resultados

# 

# Os testes realizados no ambiente virtual demonstraram o funcionamento da comunicação MQTT, do monitoramento remoto, do acionamento automático e do controle remoto dos atuadores.

# 

# As evidências encontram-se na pasta docs/evidencias.

# 

# Os resultados e os registros dos testes estão disponíveis na pasta dados. Os eventuais tempos hipotéticos são identificados como ilustrativos e não representam medições experimentais.

# 

# \## Limitações

# 

# O projeto foi desenvolvido em ambiente de simulação digital devido à indisponibilidade dos componentes físicos.

# 

# Os valores de frequência cardíaca são fictícios. Não foi realizada validação clínica ou avaliação da precisão do sensor MAX30102.

# 

# O broker público deve ser utilizado exclusivamente com dados fictícios e sem informações pessoais.

# 

# \## Links do projeto

# 

# Simulação Wokwi: https://wokwi.com/projects/482044589672558593

# 

# Vídeo-demonstrativo: https://youtu.be/Qrh6y7HJkG8

# 

# \## Instituição

# 

# Universidade Presbiteriana Mackenzie — Faculdade de Computação e Informática.

# 

# Projeto exclusivamente acadêmico, sem finalidade de diagnóstico médico.

