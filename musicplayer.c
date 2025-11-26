#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h> // Para aceitar acentos (Português)



// Ela sabe quem vem antes e quem vem depois dela (Lista Duplamente Encadeada).
typedef struct Musica {
    char titulo[100];
    char artista[100];
    int duracao; 
    struct Musica* anterior; // Ponteiro para a música anterior (para o botão 'voltar')
    struct Musica* proximo;  // Ponteiro para a próxima música
} Musica;

// Nossa "caixa" que guarda as listas (serve tanto para a Biblioteca quanto para Playlists)
typedef struct Lista {
    Musica* inicio;
    Musica* fim;
    int tamanho; // Contador para não precisarmos contar manualmente toda hora
} Lista;

// Estrutura para o Histórico (Pilha/Stack)
//LIFO
typedef struct NoPilha {
    Musica* musica;
    struct NoPilha* abaixo;
} NoPilha;

typedef struct Pilha {
    NoPilha* topo;
    int tamanho;
} Pilha;

// Estrutura para a Fila de Reprod
//FIFO
typedef struct NoFila {
    Musica* musica;
    struct NoFila* proximo;
} NoFila;

typedef struct Fila {
    NoFila* inicio;
    NoFila* fim;
    int tamanho;
} Fila;


Lista biblioteca;       // Tds as mscs cadastradas
Lista playlistAtual;    // A lista de reprodução personalizada
Pilha historico;        // Oq já ouvimos
Fila filaReproducao;    // Oq vai tocar dps
Musica* musicaAtual = NULL; // Ponteiro para oq tá tocando agora
int pausada = 0;        // Flag para saber se tá pausado (0 = tocando, 1 = pausado)

// Protótipos (Assinaturas das funções para o compilador não se perder)
void inicializarSistema();
Musica* criarMusica(char* titulo, char* artista, int duracao);
void cadastrarMusica();
void listarMusicas(Lista* lista);
void buscarMusica();
void removerMusica();
void criarPlaylist();
void adicionarNaPlaylist();
void removerDaPlaylist();
void navegarPlaylist(int direcao);
void exibirPlaylistAtual();
void reproduzirMusicaAtual();
void pushHistorico(Musica* musica);
Musica* popHistorico();
void enfileirarMusica();
Musica* desenfileirarMusica();
void exibirFila();
void avancarMusica();
void voltarMusica();
void modoAleatorio();
void pausarRetomar();
void limparBuffer();
void liberarMemoria();
void menuPrincipal();

/*
    === IMPLEMENTAÇÃO ===
    Abaixo está a mágica acontecendo.
*/

void inicializarSistema() {
    // Garante que tudo comece "zerado" para evitar lixo de memória
    biblioteca.inicio = biblioteca.fim = NULL;
    biblioteca.tamanho = 0;
    
    playlistAtual.inicio = playlistAtual.fim = NULL;
    playlistAtual.tamanho = 0;
    
    historico.topo = NULL;
    historico.tamanho = 0;
    
    filaReproducao.inicio = filaReproducao.fim = NULL;
    filaReproducao.tamanho = 0;
    
    musicaAtual = NULL;
    pausada = 0;
    
    // Semente para gerar números aleatórios diferentes a cada execução
    srand(time(NULL)); 
}

// Função auxiliar para alocar memória de uma nova música
Musica* criarMusica(char* titulo, char* artista, int duracao) {
    Musica* nova = (Musica*)malloc(sizeof(Musica));
    if (nova) {
        strcpy(nova->titulo, titulo);
        strcpy(nova->artista, artista);
        nova->duracao = duracao;
        nova->anterior = nova->proximo = NULL;
    }
    return nova;
}

void cadastrarMusica() {
    char titulo[100], artista[100];
    int duracao;
    
    printf("\n--- Cadastrar Nova Musica ---\n");
    printf("Nome da música: ");
    limparBuffer();
    fgets(titulo, 100, stdin);
    titulo[strcspn(titulo, "\n")] = 0; // Remove o \n que o fgets pega
    
    printf("Nome do artista/banda: ");
    fgets(artista, 100, stdin);
    artista[strcspn(artista, "\n")] = 0;
    
    printf("Duracao (em segundos): ");
    scanf("%d", &duracao);
    
    Musica* nova = criarMusica(titulo, artista, duracao);
    if (!nova) {
        printf(" Erro critico: Memoria insuficiente!\n");
        return;
    }
    
    // Insere sempre no final da lista (biblioteca)
    if (biblioteca.inicio == NULL) {
        biblioteca.inicio = biblioteca.fim = nova;
    } else {
        biblioteca.fim->proximo = nova;
        nova->anterior = biblioteca.fim;
        biblioteca.fim = nova;
    }
    biblioteca.tamanho++;
    
    printf("Sucesso! '%s' foi adicionada a biblioteca.\n", titulo);
}

void listarMusicas(Lista* lista) {
    if (lista->inicio == NULL) {
        printf("📭 A lista esta vazia no momento.\n");
        return;
    }
    
    Musica* atual = lista->inicio;
    int i = 1;
    printf("\n--- Lista de Musicas (%d faixas) ---\n", lista->tamanho);
    while (atual) {
        int min = atual->duracao / 60;
        int seg = atual->duracao % 60;
        // %02d garante que 5 segundos apareça como 05 e não apenas 5
        printf("%d. '%s' - %s (%02d:%02d)\n", i++, atual->titulo, 
               atual->artista, min, seg);
        atual = atual->proximo;
    }
}

void buscarMusica() {
    char termo[100];
    int opcao;
    
    printf("\n🔍 Vamos procurar...\n");
    printf("1. Buscar por titulo\n");
    printf("2. Buscar por artista\n");
    printf("Sua escolha: ");
    scanf("%d", &opcao);
    limparBuffer();
    
    printf("O que deseja encontrar? ");
    fgets(termo, 100, stdin);
    termo[strcspn(termo, "\n")] = 0;
    
    Musica* atual = biblioteca.inicio;
    int encontradas = 0;
    
    printf("\n🔎 Resultados:\n");
    while (atual) {
        int corresponde = 0;
        // strstr verifica se o termo existe dentro da string 
        if (opcao == 1) {
            corresponde = (strstr(atual->titulo, termo) != NULL);
        } else {
            corresponde = (strstr(atual->artista, termo) != NULL);
        }
        
        if (corresponde) {
            int min = atual->duracao / 60;
            int seg = atual->duracao % 60;
            printf("• '%s' - %s (%02d:%02d)\n", atual->titulo, 
                   atual->artista, min, seg);
            encontradas++;
        }
        atual = atual->proximo;
    }
    
    if (encontradas == 0) {
        printf("Que pena, nao encontramos nada com '%s'.\n", termo);
    }
}

void removerMusica() {
    if (biblioteca.inicio == NULL) {
        printf("Nada para remover, a biblioteca esta vazia!\n");
        return;
    }
    
    listarMusicas(&biblioteca);
    int pos;
    printf("\nDigite o numero da musica que deseja apagar: ");
    scanf("%d", &pos);
    
    if (pos < 1 || pos > biblioteca.tamanho) {
        printf(" Posicao invalida!\n");
        return;
    }
    
    // Navega até a música escolhida na biblioteca
    Musica* musicaParaRemover = biblioteca.inicio;
    for (int i = 1; i < pos; i++) {
        musicaParaRemover = musicaParaRemover->proximo;
    }
    
    // Se a música que vamos apagar for a que está tocando agora, paramos ela.
    if (musicaAtual == musicaParaRemover) {
        musicaAtual = NULL;
        printf("A musica atual foi parada pois sera excluída.\n");
    }
    
 
    Musica* tempPlaylist = playlistAtual.inicio;
    while (tempPlaylist) {
        if (strcmp(tempPlaylist->titulo, musicaParaRemover->titulo) == 0 && 
            strcmp(tempPlaylist->artista, musicaParaRemover->artista) == 0) {
            
            // Reorganiza os ponteiros da Playlist
            if (tempPlaylist->anterior) tempPlaylist->anterior->proximo = tempPlaylist->proximo;
            if (tempPlaylist->proximo) tempPlaylist->proximo->anterior = tempPlaylist->anterior;
            if (playlistAtual.inicio == tempPlaylist) playlistAtual.inicio = tempPlaylist->proximo;
            if (playlistAtual.fim == tempPlaylist) playlistAtual.fim = tempPlaylist->anterior;
            
            playlistAtual.tamanho--;
            Musica* paraLiberar = tempPlaylist;
            tempPlaylist = tempPlaylist->proximo;
            free(paraLiberar); 
        } else {
            tempPlaylist = tempPlaylist->proximo;
        }
    }
    
  
    if (musicaParaRemover->anterior) musicaParaRemover->anterior->proximo = musicaParaRemover->proximo;
    if (musicaParaRemover->proximo) musicaParaRemover->proximo->anterior = musicaParaRemover->anterior;
    if (biblioteca.inicio == musicaParaRemover) biblioteca.inicio = musicaParaRemover->proximo;
    if (biblioteca.fim == musicaParaRemover) biblioteca.fim = musicaParaRemover->anterior;
    
    printf(" Musica '%s' foi removida do sistema!\n", musicaParaRemover->titulo);
    free(musicaParaRemover);
    biblioteca.tamanho--;
}

void criarPlaylist() {
    // Limpeza radical: apaga toda a playlist atual para começar uma nova
    Musica* atual = playlistAtual.inicio;
    while (atual) {
        Musica* prox = atual->proximo;
        free(atual);
        atual = prox;
    }
    playlistAtual.inicio = playlistAtual.fim = NULL;
    playlistAtual.tamanho = 0;
    musicaAtual = NULL;
    
    printf(" Nova playlist criada e limpa! Use 'Adicionar a Playlist' para colocar musicas nela.\n");
}

void adicionarNaPlaylist() {
    if (biblioteca.inicio == NULL) {
        printf("A biblioteca esta vazia! Cadastre musicas primeiro.\n");
        return;
    }
    
    listarMusicas(&biblioteca);
    int pos;
    printf("\nQual o numero da musica que vai para a playlist? ");
    scanf("%d", &pos);
    
    if (pos < 1 || pos > biblioteca.tamanho) {
        printf("Opcao invalida!\n");
        return;
    }
    
    // Busca o original na biblioteca
    Musica* orig = biblioteca.inicio;
    for (int i = 1; i < pos; i++) {
        orig = orig->proximo;
    }
    
    // Isso é importante: se alterarmos a playlist, a biblioteca fica intacta
    Musica* copia = criarMusica(orig->titulo, orig->artista, orig->duracao);
    
    if (playlistAtual.inicio == NULL) {
        playlistAtual.inicio = playlistAtual.fim = copia;
    } else {
        playlistAtual.fim->proximo = copia;
        copia->anterior = playlistAtual.fim;
        playlistAtual.fim = copia;
    }
    playlistAtual.tamanho++;
    
    printf("➕ '%s' agora faz parte da playlist!\n", orig->titulo);
}

void removerDaPlaylist() {
    if (playlistAtual.inicio == NULL) {
        printf("A playlist ja esta vazia!\n");
        return;
    }
    
    exibirPlaylistAtual();
    int pos;
    printf("\nNumero da musica para remover da playlist: ");
    scanf("%d", &pos);
    
    if (pos < 1 || pos > playlistAtual.tamanho) {
        printf("Numero invalido!\n");
        return;
    }
    
    Musica* atual = playlistAtual.inicio;
    for (int i = 1; i < pos; i++) {
        atual = atual->proximo;
    }
    
    // Se removermos o que tá tocando, para o player
    if (musicaAtual == atual) {
        musicaAtual = NULL;
        printf(" Reproducao parada (musica removida).\n");
    }
    
  
    if (atual->anterior) atual->anterior->proximo = atual->proximo;
    if (atual->proximo) atual->proximo->anterior = atual->anterior;
    if (playlistAtual.inicio == atual) playlistAtual.inicio = atual->proximo;
    if (playlistAtual.fim == atual) playlistAtual.fim = atual->anterior;
    
    printf(" '%s' saiu da playlist!\n", atual->titulo);
    free(atual);
    playlistAtual.tamanho--;
}

void navegarPlaylist(int direcao) {
    if (playlistAtual.inicio == NULL) {
        printf(" Playlist vazia! Adicione musicas antes de tocar.\n");
        return;
    }
    
    if (musicaAtual == NULL) {
        // Se nada tá tocando, começa do início
        musicaAtual = playlistAtual.inicio;
    } else {
        if (direcao == 1) { // Avançar
            if (musicaAtual->proximo) {
                musicaAtual = musicaAtual->proximo;
            } else {
                printf(" Fim da playlist alcancado!\n");
                return;
            }
        } else { // Voltar
            if (musicaAtual->anterior) {
                musicaAtual = musicaAtual->anterior;
            } else {
                printf(" Ja estamos na primeira masica!\n");
                return;
            }
        }
    }
    
    reproduzirMusicaAtual();
}

void exibirPlaylistAtual() {
    printf("\n---  Playlist Atual ---");
    listarMusicas(&playlistAtual);
}

void reproduzirMusicaAtual() {
    if (!musicaAtual) {
        printf("Nada selecionado para tocar!\n");
        return;
    }
    
    // Adiciona ao histórico antes de tocar
    pushHistorico(musicaAtual);
    pausada = 0;
    
    int min = musicaAtual->duracao / 60;
    int seg = musicaAtual->duracao % 60;
    
    printf("\n╔══════════════════════════════════════╗\n");
    printf("   AGORA TOCANDO: \n");
    printf("  '%s' \n", musicaAtual->titulo);
    printf("  %s \n", musicaAtual->artista);
    printf("   %02d:%02d\n", min, seg);
    printf("╚══════════════════════════════════════╝\n");
}


void pushHistorico(Musica* musica) {
    NoPilha* novo = (NoPilha*)malloc(sizeof(NoPilha));
    if (novo) {
        novo->musica = musica;
        novo->abaixo = historico.topo;
        historico.topo = novo;
        historico.tamanho++;
        
        // Mantém apenas as últimas 10 para economizar memória e não poluir
        if (historico.tamanho > 10) {
            NoPilha* atual = historico.topo;
            NoPilha* anterior = NULL;
            // Desce até o fundo da pilha
            while (atual->abaixo) {
                anterior = atual;
                atual = atual->abaixo;
            }
            if (anterior) {
                anterior->abaixo = NULL;
                free(atual);
                historico.tamanho--;
            }
        }
    }
}

// Desempilha do histórico
Musica* popHistorico() {
    if (historico.topo == NULL) {
        return NULL;
    }
    
    // Precisamos remover a música atual do topo primeiro, 
    // porque queremos voltar para a ANTERIOR a ela.
    NoPilha* topo = historico.topo;
    // Se o topo é a música que está tocando agora, precisamos ver o que tem abaixo
    if (topo->musica == musicaAtual && topo->abaixo != NULL) {
        historico.topo = topo->abaixo;
        free(topo);
        topo = historico.topo; // Agora o topo é a música anterior real
    }
    
    Musica* musica = topo->musica;
    historico.topo = topo->abaixo;
    free(topo);
    historico.tamanho--;
    
    return musica;
}

void voltarMusica() {
    Musica* anterior = popHistorico();
    if (anterior) {
        musicaAtual = anterior;
        printf(" Voltando para a faixa anterior...\n");
        reproduzirMusicaAtual();
    } else {
        printf(" Historico vazio ou indisponivel!\n");
    }
}

void enfileirarMusica() {
    if (biblioteca.inicio == NULL) {
        printf("Biblioteca vazia!\n");
        return;
    }
    
    listarMusicas(&biblioteca);
    int pos;
    printf("\nEscolha a musica para adicionar a Fila de Espera: ");
    scanf("%d", &pos);
    
    if (pos < 1 || pos > biblioteca.tamanho) {
        printf("Opção inválida!\n");
        return;
    }
    
    Musica* orig = biblioteca.inicio;
    for (int i = 1; i < pos; i++) {
        orig = orig->proximo;
    }
    
    NoFila* novo = (NoFila*)malloc(sizeof(NoFila));
    if (novo) {
        novo->musica = orig; // Na fila apontamos para a original, sem criar cópia
        novo->proximo = NULL;
        
        if (filaReproducao.fim == NULL) {
            filaReproducao.inicio = filaReproducao.fim = novo;
        } else {
            filaReproducao.fim->proximo = novo;
            filaReproducao.fim = novo;
        }
        filaReproducao.tamanho++;
        
        printf(" '%s' foi adicionada a fila de espera!\n", orig->titulo);
    }
}

Musica* desenfileirarMusica() {
    if (filaReproducao.inicio == NULL) {
        return NULL;
    }
    
    NoFila* primeiro = filaReproducao.inicio;
    Musica* musica = primeiro->musica;
    filaReproducao.inicio = primeiro->proximo;
    
    if (filaReproducao.inicio == NULL) {
        filaReproducao.fim = NULL;
    }
    
    free(primeiro);
    filaReproducao.tamanho--;
    return musica;
}

void avancarMusica() {
    // Prioridade: Verificar se tem algo na Queue
    Musica* proximaDaFila = desenfileirarMusica();
    
    if (proximaDaFila) {
        printf("⏭ Tocando proxima da Fila de Espera...\n");
        musicaAtual = proximaDaFila;
        reproduzirMusicaAtual();
    } else {
        // Se a fila estiver vazia, avança na Playlist normal
        printf("ℹ Fila vazia, seguindo a playlist normal.\n");
        navegarPlaylist(1);
    }
}

void exibirFila() {
    if (filaReproducao.inicio == NULL) {
        printf(" A fila de reproducao esta vazia.\n");
        return;
    }
    
    NoFila* atual = filaReproducao.inicio;
    int i = 1;
    printf("\n--- ⏳ Fila de Reproducao (%d) ---\n", filaReproducao.tamanho);
    while (atual) {
        int min = atual->musica->duracao / 60;
        int seg = atual->musica->duracao % 60;
        printf("%d. '%s' - %s (%02d:%02d)\n", i++, atual->musica->titulo, 
               atual->musica->artista, min, seg);
        atual = atual->proximo;
    }
}

void modoAleatorio() {
    if (playlistAtual.inicio == NULL) {
        printf("Crie uma playlist primeiro para usar o modo aleatorio!\n");
        return;
    }
    
    // Escolhe um número entre 1 e o tamanho da playlist
    int pos = rand() % playlistAtual.tamanho + 1;
    Musica* atual = playlistAtual.inicio;
    for (int i = 1; i < pos; i++) {
        atual = atual->proximo;
    }
    
    printf(" O destino escolheu...\n");
    musicaAtual = atual;
    reproduzirMusicaAtual();
}

void pausarRetomar() {
    if (!musicaAtual) {
        printf("Nenhuma musica tocando para pausar!\n");
        return;
    }
    
    pausada = !pausada;
    if (pausada) printf("⏸️ Musica PAUSADA.\n");
    else printf("▶️ Musica RETOMADA.\n");
}

// Limpa o buffer do teclado para evitar erros com fgets após um scanf
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void liberarMemoria() {
    printf("\n Realizando limpeza de memoria e desligando...\n");
    
    // Liberar biblioteca
    Musica* atual = biblioteca.inicio;
    while (atual) {
        Musica* prox = atual->proximo;
        free(atual);
        atual = prox;
    }
    
    // Liberar playlist
    atual = playlistAtual.inicio;
    while (atual) {
        Musica* prox = atual->proximo;
        free(atual);
        atual = prox;
    }
    
    // Liberar histórico
    NoPilha* noPilha = historico.topo;
    while (noPilha) {
        NoPilha* prox = noPilha->abaixo;
        free(noPilha);
        noPilha = prox;
    }
    
    // Liberar fila
    NoFila* noFila = filaReproducao.inicio;
    while (noFila) {
        NoFila* prox = noFila->proximo;
        free(noFila);
        noFila = prox;
    }
}

void menuPrincipal() {
    int opcao;
    
    do {
        printf("\n╔════════════════════════════════╗\n");
        printf("║   🎵 MUSIC PLAYER SIMULATOR    ║\n");
        printf("╠════════════════════════════════╣\n");
        printf("║ 1. Gerenciar Biblioteca        ║\n");
        printf("║ 2. Gerenciar Playlist          ║\n");
        printf("║ 3. Player (Tocar/Pausar)       ║\n");
        printf("║ 4. Historico e Fila            ║\n");
        printf("║ 0. Sair                        ║\n");
        printf("╚════════════════════════════════╝\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        
        switch (opcao) {
            case 1: {
                int subopcao;
                do {
                    printf("\n--- 📚 Biblioteca Musical ---\n");
                    printf("1. Cadastrar Nova Musica\n");
                    printf("2. Ver Todas as Musicas\n");
                    printf("3. Buscar Musica\n");
                    printf("4. Remover da Biblioteca\n");
                    printf("0. Voltar ao Menu Principal\n");
                    printf("Opcao: ");
                    scanf("%d", &subopcao);
                    
                    switch (subopcao) {
                        case 1: cadastrarMusica(); break;
                        case 2: listarMusicas(&biblioteca); break;
                        case 3: buscarMusica(); break;
                        case 4: removerMusica(); break;
                    }
                } while (subopcao != 0);
                break;
            }
            
            case 2: {
                int subopcao;
                do {
                    printf("\n--- 📝 Editor de Playlist ---\n");
                    printf("1. Criar Nova Playlist (Limpar atual)\n");
                    printf("2. Adicionar Musica a Playlist\n");
                    printf("3. Remover Musica da Playlist\n");
                    printf("4. Ver Playlist Atual\n");
                    printf("0. Voltar\n");
                    printf("Opcao: ");
                    scanf("%d", &subopcao);
                    
                    switch (subopcao) {
                        case 1: criarPlaylist(); break;
                        case 2: adicionarNaPlaylist(); break;
                        case 3: removerDaPlaylist(); break;
                        case 4: exibirPlaylistAtual(); break;
                    }
                } while (subopcao != 0);
                break;
            }
            
            case 3: {
                int subopcao;
                do {
                    printf("\n--- ▶️ Controle de Reproducao ---\n");
                    if (musicaAtual) printf("   (Em foco: %s)\n", musicaAtual->titulo);
                    printf("1. Play (Tocar Selecionada)\n");
                    printf("2. Next (Proxima)\n");
                    printf("3. Previous (Anterior)\n");
                    printf("4. Pause/Resume\n");
                    printf("5. Shuffle (Aleatorio)\n");
                    printf("0. Voltar\n");
                    printf("Opcao: ");
                    scanf("%d", &subopcao);
                    
                    switch (subopcao) {
                        case 1: reproduzirMusicaAtual(); break;
                        case 2: navegarPlaylist(1); break;
                        case 3: navegarPlaylist(0); break;
                        case 4: pausarRetomar(); break;
                        case 5: modoAleatorio(); break;
                    }
                } while (subopcao != 0);
                break;
            }
            
            case 4: {
                int subopcao;
                do {
                    printf("\n--- 🕰️ Histiorico e Fila ---\n");
                    printf("1. Voltar (Historico)\n");
                    printf("2. Adicionar a Fila de Espera\n");
                    printf("3. Pular para proxima da Fila\n");
                    printf("4. Ver Fila de Espera\n");
                    printf("0. Voltar\n");
                    printf("Opcao: ");
                    scanf("%d", &subopcao);
                    
                    switch (subopcao) {
                        case 1: voltarMusica(); break;
                        case 2: enfileirarMusica(); break;
                        case 3: avancarMusica(); break;
                        case 4: exibirFila(); break;
                    }
                } while (subopcao != 0);
                break;
            }
        }
    } while (opcao != 0);
}

int main() {
    setlocale(LC_ALL, "Portuguese"); 
    
    printf("\n📀 Inicializando o Sistema de Som...\n");
    inicializarSistema();
    

    
    menuPrincipal();
    
    liberarMemoria();
    printf("👋 Obrigado por usar o MusicPlayer Simulator! Até a próxima.\n");
    return 0;
}