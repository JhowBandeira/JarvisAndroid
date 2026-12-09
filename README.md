# JARVIS LOCAL — Android 0.1.0

Protótipo Android nativo ARM64, em português, para Samsung Galaxy S20 (8 GB de RAM, 128 GB de armazenamento). O chat usa inferência real via JNI + llama.cpp (tag b5046), não um servidor ou uma API simulada. Não há permissão INTERNET no aplicativo. O download do arquivo GGUF é feito separadamente pelo navegador. Interface escura, núcleo gráfico, histórico local, microfone com reconhecimento no dispositivo quando disponível e voz offline opcional.

## Compilar no Codemagic

1. Extraia o ZIP. Crie um repositório GitHub (preferencialmente privado), por exemplo `jarvis-local`.
2. Envie **o conteúdo** da pasta `JarvisAndroid` à raiz do repositório, incluindo `codemagic.yaml`, `settings.gradle`, `build.gradle` e a pasta `app`. Não envie arquivos GGUF.
3. Entre em https://codemagic.io/ e vincule o repositório (Add application > GitHub > selecionar repositório).
4. Selecione configuração por `codemagic.yaml`. Escolha o workflow `JARVIS Local - Android ARM64` (`jarvis-android`) e clique em Start new build.
5. Se a compilação e o lint concluírem, baixe `JARVIS-Local-0.1.0-arm64.apk` em Artifacts. O APK de teste é assinado automaticamente com chave debug; não é uma publicação Play Store. Builds de máquinas diferentes podem ter assinaturas diferentes; para atualização sem perda de dados, configure uma chave de assinatura persistente antes das futuras versões.
6. Transfira para o S20 e autorize a instalação dessa origem no Android. Abra o aplicativo.

O workflow instala Android SDK 35, NDK 27.2.12479018, CMake 3.22.1, Gradle 8.9 (com verificação de checksum), e usa Java 17 e AGP 8.7.3. CMake baixa a versão fixada de llama.cpp durante o build. A máquina de CI precisa de acesso aos repositórios oficiais e internet. O projeto não inclui o SDK, Gradle nem o código-fonte de terceiros.

## Carregar IA

- Baixe pelo navegador um **modelo de chat** em GGUF de fonte confiável, com template de chat embutido e licença compatível com seu uso. Para o S20, comece com 1B ou 3B quantizado Q4_K_M. A família de modelos discutida anteriormente pode ser importada da mesma maneira, desde que o formato e a arquitetura sejam suportados pelo runtime. Não há necessidade de computador ligado.
- Em Modelos > Importar arquivo GGUF, selecione o arquivo. O app copia para seu armazenamento privado, portanto é necessário espaço livre para ambas as cópias durante a importação. Depois, você pode excluir a cópia original em Downloads. Toque em Carregar modelo.
- No Chat, envie uma mensagem. A primeira geração pode demorar. O app limita contexto a 2048 tokens, usa 4 threads de CPU, até 320 novos tokens por resposta. O histórico completo fica no dispositivo, mas apenas a parte recente é fornecida à IA. Se houver erro de contexto, inicie uma nova conversa ou encurte a mensagem.
- Descarregue a IA antes de trocar ou apagar o modelo. A versão 8B é experimental no S20; não garantimos que a RAM física disponível baste. Não se carrega automaticamente ao iniciar o app, para evitar travamento recorrente.

## Voz e estudos

O botão de microfone usa o serviço de reconhecimento **no dispositivo** do Android 12+ se disponível (sem fallback online). Instale o idioma português no serviço de voz do aparelho. Em Modelos, habilite a leitura das respostas; a voz precisa estar instalada e não exigir rede. A identidade/gênero da voz depende do pacote Android instalado. O app não escuta continuamente.

Na aba Estudos, registre minutos líquidos, consulte a meta de 400h e o ciclo semanal de 28h. Ative os lembretes e autorize notificações. Horários iniciais editáveis: 19h nos dias úteis e 8h no fim de semana. Alarmes são inexatos; o Android pode atrasá-los, especialmente com economia de bateria ou app forçado a parar. A programação é refeita no boot quando o sistema permite. O app não altera outros aplicativos nem executa comandos arbitrários.

## Verificação de instalação (primeiro teste no S20)

- Abrir o APK, verificar as três abas e importar um modelo pequeno; carregar e responder a 'Olá, responda em português'.
- Ativar modo avião e repetir a mensagem; testar histórico e descarregar modelo.
- Testar microfone e TTS em modo avião com pacotes locais instalados.
- Registrar 30 minutos de estudo e verificar a persistência após reabrir.
- Ativar notificação e escolher horário alguns minutos à frente; verificar alerta com a tela apagada.

## Limitações da entrega

O ambiente de criação não possui Android SDK/NDK ou Gradle e não consegue resolver os servidores de download. Não houve compilação APK, teste de inferência ou teste físico. A configuração YAML, XML e a estrutura de fontes foram verificadas estaticamente. A primeira build no Codemagic e o teste no aparelho são etapas necessárias. Não há ativação por palavra-chave permanente, assistente padrão Android, leitura de PDF, pesquisa online ou integração com outros apps nesta versão. O motor usa uma versão fixada de 2025 para estabilidade de API; revise versões e segurança antes de distribuir a terceiros. O APK debug serve apenas para testes pessoais.

Referências: https://docs.codemagic.io/yaml-quick-start/building-a-native-android-app/ ; https://github.com/ggml-org/llama.cpp/tree/b5046 . O llama.cpp é distribuído sob licença MIT e modelos têm licenças próprias; preserve os avisos de terceiros conforme aplicável.
