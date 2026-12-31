# Cine360 0.33 para Xbox 360 RGH

Filmes e séries online, sem PC durante o uso. O menu mantém a composição em 1920 × 1080. A versão 0.33 fixa a meta de apresentação em 60 quadros por segundo. O controle não altera a taxa nem a qualidade.

## Instalação

Extraia a pasta Cine360-033 no HD ou pendrive e mantenha a cópia anterior para comparação. Confira data, hora e rede do Xbox. Se a TV aceitar, configure o console para 1080p a 60 Hz e abra default.xex no Aurora.

## Catálogo contínuo

O XEX traz um índice de 24.240 títulos distintos do MegaFlix, com 16.945 filmes e 7.295 séries. O índice guarda nomes, identificadores e referências de cartazes. A reprodução consulta o serviço online. As capas são baixadas conforme a navegação, com espaço para 36 imagens na memória. A exportação não trouxe cartaz para 41 títulos.

O início e as abas Filmes e Séries acessam o índice inteiro. A busca percorre todos os títulos da sessão, sem diferenciar maiúsculas, acentos ou pontuação. A lista começa com destaques que indicaram Upbolt em PT-BR. Ao abrir, o app tenta incorporar lançamentos em segundo plano. START repete essa consulta. As novidades ficam na memória até o encerramento. A seleção por gênero recebe dados do servidor em segundo plano e amplia a lista automaticamente. A contagem pode crescer enquanto a categoria estiver aberta.

O catálogo completo aparece por padrão. BACK ativa o filtro Upbolt. O app confere fontes próximas da seleção progressivamente. O filtro pode demorar, especialmente em séries. A verificação inicial usa a primeira temporada listada e a lista de episódios é revista na abertura de cada temporada. O campo brasileiro do catálogo indica o idioma. A presença no catálogo não garante reprodução nem dublagem.

## Controles

| Tela | Botões |
| --- | --- |
| Catálogo | Setas movem o foco. A abre detalhes. LB e RB mudam de aba. LT e RT saltam dez títulos. BACK alterna o filtro Upbolt. START atualiza os lançamentos. |
| Pesquisa | X abre o teclado. Setas e A digitam. X apaga, Y insere espaço e START pesquisa. |
| Categorias | Y abre os gêneros. LB e RB alternam entre filmes e séries. A confirma. |
| Detalhes | A reproduz. Y alterna fontes quando o catálogo completo está ativo. Upbolt tem prioridade quando disponível. |
| Séries | Cima e baixo trocam a temporada. Esquerda e direita trocam o episódio. |
| Reprodução | A pausa ou continua. Cima e baixo mostram a barra. Esquerda e direita ou LB e RB saltam cerca de dez segundos, conforme o segmento ou quadro-chave disponível. |
| Voltar | B fecha o painel, interrompe a reprodução ou volta uma tela. START + BACK no menu encerra o app. |

## Reprodução

O player prefere variantes HLS leves e usa uma área de vídeo de 640 × 360. Em saídas progressivas compatíveis, o Xenos amplia a imagem. A resolução indicada na barra vem da fonte. A indicação de 60 Hz é a meta do player. O aplicativo preserva o modo físico selecionado no Xbox.

O decodificador prepara até doze quadros. A apresentação começa com seis quadros em espera e usa o tempo original do vídeo. Para material abaixo de 60 fps, o player mistura quadros vizinhos e evita a mistura em cortes detectados. Essa técnica pode deixar rastros em movimento rápido. A taxa alcançada varia com o console, a rede e a dificuldade de decodificação.

## Diagnóstico

Se a tela ficar preta, segure LB ao iniciar para usar a área original do sistema sem a sobreposição do Guia. Se o filme travar, volte com B e copie Cine360-033.txt da pasta do XEX ou do cache antes de reabrir o app. Informe título, episódio e minuto do problema. Output fps x100 dividido por 100 indica a média de apresentações durante o período ativo. Rebuffers conta esperas por quadros após o início. Segment wait ms registra o tempo de espera de rede em primeiro plano.

Para capturar o menu, crie captura.txt ao lado do XEX. Cine360-033.bmp registra a tela interna. Se o DNS do Xbox expirar ou retornar estado 1, o app consulta o domínio via DNS público do Google por HTTPS. As capas vêm de image.tmdb.org. Projeto independente, sem endosso do TMDB.
