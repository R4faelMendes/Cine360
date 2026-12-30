# Cine360 0.27 para Xbox 360 RGH

Extraia Cine360-027 em pasta nova. Abra default.xex pelo Aurora sem segurar botões. O app usa a rede do console e dispensa PC.

## Se ficar preto

Espere dez segundos sem apertar botões. No menu, segure START e BACK juntos para sair. Se o app voltar sozinho, confira também o log.
Envie a última linha de Cine360-027.txt na pasta do XEX e informe se sentiu zero, uma ou duas vibrações no controle 1.
A primeira marca entrada no app. A segunda indica envio do primeiro quadro. O log depende de permissão de escrita.
A linha "27 60 quadros enviados" indica que o menu continuou atualizando. "GPU timeout etapa" identifica espera excessiva por confirmação de troca (1), endereço (2), atualização de tela (3), leitura de comandos (4), processamento (5) ou espaço na fila (6). O app solicita encerramento nesses casos.

## Reprodução

Y na tela inicial consulta o catálogo. Nos detalhes, A tenta as fontes disponíveis. RB tenta Vidnest e, em falhas de conexão, busca Jodwish e Upbolt do mesmo item PT-BR. Clique no analógico direito para testar Upbolt. B cancela entre tentativas.

O cliente guarda até oito entradas DNS por 30 segundos. Playlists e segmentos HLS têm até duas novas tentativas em falhas transitórias.

## Verificação

Xenia com Direct3D 12 registrou 215 trocas de quadro. A captura da janela oculta saiu preta. O emulador recusou gravação na pasta do jogo. Imagem, Guia Xbox, áudio e reprodução no RGH seguem sem confirmação.
Os nove testes simulados de HLS passaram. No Windows, Jodwish retornou 295 segmentos e Upbolt 871. Vidnest forneceu URLs MP4 do catálogo BR. A conexão TCP expirou com erro 10060 em fs5 e fs10. A faixa de áudio não foi verificada.
