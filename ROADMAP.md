# HellixEngine — estado e roadmap

A HellixEngine é uma engine 2D com núcleo em C++20 e foco em jogos que trabalham em pixels. O projeto tem três alvos principais: `HellixCore`, `Sandbox` e `HellixEditor`. O [Sandbox](sandbox/src/quad_layer.hpp) exercita a API pública da engine com uma cena carregada de arquivo. A [arquitetura](ARCHITECTURE.md) detalha os contratos e a estrutura do projeto.

## O que já foi feito

- [x] **Núcleo e plataforma.** Janela GLFW com contexto OpenGL 3.3, ciclo de atualização e renderização, camadas, overlays e eventos. As camadas são desacopladas enquanto o contexto gráfico e o VFS ainda estão disponíveis.
- [x] **Input e utilitários.** Estado do teclado e do mouse, eixos direcionais, eventos de janela, logging, temporização e tipos matemáticos para vetores e matrizes.
- [x] **Arquivos e imagens.** VFS com aliases como `assets://` e `engine://`, leitura e escrita de texto e binários e carregamento de imagens via `stb_image`.
- [x] **API gráfica.** Vertex buffers, index buffers, layouts de vértices, vertex arrays, shaders e comandos de renderização com implementação OpenGL.
- [x] **Renderização 2D.** Câmera ortográfica com ajuste à proporção do framebuffer, `Texture2D` com filtragem `nearest` e `Renderer2D` com batching de quads coloridos e texturizados, transparência, rotação e repetição de textura.
- [x] **Grafo de cena.** `Scene`, entidades com relações de pai e filho, transformações locais e herdadas, componentes tipados e `SpriteRendererComponent`.
- [x] **Carregamento de cenas.** `SceneLoader` para o formato JSON v1, com câmera, hierarquia, transformações e sprites. O loader valida os campos e compartilha texturas pelo caminho dentro de um carregamento. A [cena padrão](sandbox/assets/scenes/default_scene.json) já é usada pelo Sandbox.
- [x] **Base do editor.** Executável `HellixEditor` com janela e ciclo de aplicação. O repositório já inclui Dear ImGui Docking e pybind11 como dependências.

## O que falta fazer

### Cenas, conteúdo e editor

- [ ] Salvar cenas em JSON, incluindo caminhos de assets, e testar o ciclo de carregar, editar, salvar e recarregar.
- [ ] Definir identificadores persistentes para referências entre entidades em arquivos de cena. Hoje os IDs identificam entidades durante a execução.
- [ ] Adicionar regiões de textura e spritesheets, animações de sprites e suporte a tilemaps.
- [ ] Construir o fluxo básico do editor: viewport, hierarquia, seleção, inspector e abertura e salvamento de cenas.
- [ ] Definir o carregamento e o ciclo de vida de assets usados em várias cenas, como texturas, shaders, mapas e áudio.

### Fluxo em pixels e pixel art

- [x] Usar **pixels lógicos** como unidade de posição, tamanho de sprite e altura da câmera. A arquitetura define a convenção de eixos, a referência para o tamanho de tiles e as conversões de coordenadas entre janela e mundo.
- [ ] Permitir configurar a **resolução interna do jogo** e apresentá-la na janela com escala inteira em modo pixel-perfect, mantendo a proporção. Definir o comportamento quando a janela for menor que a resolução interna.
- [ ] Alinhar a renderização de sprites e da câmera à grade de pixels quando o modo pixel-perfect estiver ativo. Validar cenas com movimento subpixel, zoom e redimensionamento para evitar que pixels tremam ou apareçam com tamanhos diferentes.

O Sandbox já usa pixels lógicos na cena JSON e registra a posição do mundo ao clicar. A resolução interna e o alinhamento pixel-perfect são as próximas etapas desse fluxo.

### Gameplay em C++ e/ou Python — planejado

| Fluxo | Linguagem de gameplay |
| --- | --- |
| Projeto criado no editor | Python como fluxo padrão de scripting. |
| Engine como biblioteca ou SDK, sem o editor | C++ nativo, Python ou uma combinação de C++ e Python no mesmo jogo. |

- [ ] Definir uma API de gameplay compartilhada para entidades, componentes, cenas, input e eventos. Usar o pybind11 já presente no projeto como ponto de partida para avaliar os bindings.
- [ ] Integrar o runtime Python, incluindo carregamento de scripts, ciclo de vida dos componentes de script e diagnóstico de exceções com contexto de cena e entidade.
- [ ] Validar três exemplos pequenos: gameplay em C++, gameplay em Python e um jogo que combine componentes C++ com scripts Python.
- [ ] Documentar e empacotar o uso da engine fora do editor, incluindo a distribuição de dependências Python quando um jogo usar scripts.

### Subsistemas de jogo e qualidade

- [ ] Implementar colisão e física 2D, incluindo passo fixo, consultas e gatilhos.
- [ ] Integrar reprodução de áudio ao ciclo da engine e expor uma API para o jogo.
- [ ] Adicionar integração contínua e testes de regressão para build, VFS, hierarquia, serialização, renderização e, quando disponível, scripting.
- [ ] Verificar o fluxo de build e execução em Windows e Linux e documentar a configuração de cada plataforma.
