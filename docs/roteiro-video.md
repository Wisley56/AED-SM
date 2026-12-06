# Roteiro do vídeo (máx. 2 min)

Gravar a tela com o OBS (ou Xbox Game Bar: Win + Alt + R). Narração curta, cada integrante pode falar um trecho.

| Tempo | O que mostrar | Fala (resumo) |
|---|---|---|
| 0:00–0:15 | Diagrama de componentes | O que é o EduStream e o caminho professor → servidor → aluno |
| 0:15–0:30 | Abrindo `start-server.bat`, `edustream-tx`, `edustream-rx` | Inicia a aula, aluno conecta |
| 0:30–0:45 | Aluno vendo e ouvindo; tecla `m` | Áudio e vídeo chegando, mute funcionando |
| 0:45–1:05 | Cronômetro filmado ao lado da janela do aluno, com buffer 0 e 500 | Teste de latência e o efeito do jitter buffer |
| 1:05–1:20 | 3 a 5 receptores abertos + Gerenciador de Tarefas | Vários alunos, FPS e CPU |
| 1:20–1:40 | clumsy com 2% e 5% de perda | Artefatos e recuperação no próximo I-frame |
| 1:40–1:50 | Fechar o professor e abrir de novo | Aluno reconecta sozinho |
| 1:50–2:00 | Tabela de resultados | Quais RNF foram atendidos |
