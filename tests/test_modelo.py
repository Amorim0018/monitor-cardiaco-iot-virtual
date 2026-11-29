"""Teste do modelo lógico em Python; não executa firmware nem rede MQTT."""
def estado(bpm, modo):
    alerta = bpm < 50 or bpm > 100
    ativo = alerta if modo == 'AUTO' else modo == 'ON'
    return int(ativo)

casos = [(72,'AUTO',0),(85,'AUTO',0),(98,'AUTO',0),(115,'AUTO',1),
         (130,'AUTO',1),(45,'AUTO',1),(40,'AUTO',1),(78,'AUTO',0),
         (78,'ON',1),(78,'OFF',0),(78,'AUTO',0)]
if __name__ == '__main__':
    print('MODELO LOGICO PYTHON — nao valida firmware, Wokwi ou MQTT')
    for i,(bpm,modo,esperado) in enumerate(casos,1):
        observado = estado(bpm,modo)
        assert observado == esperado
        print(f'T{i:02d}: BPM={bpm} modo={modo} LED={observado} buzzer={observado} PASS')
    print(f'{len(casos)}/{len(casos)} casos aprovados no modelo independente')
