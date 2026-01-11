/* bst_disk.c — Árvore Binária de Pesquisa (BST) persistente em disco.  */
// Arquivo fonte que implementa uma BST onde cada nó é armazenado em uma página no disco.

/*
 * Modelo educacional: 1 nó = 1 página fixa (4096B).
 * - Metapágina (pág. 0): header com root e lista livre.
 * - Nó em disco: key, left_pid, right_pid, parent_pid.
 * - Operações: abrir/criar, inserir, buscar, percursos (DFS/BFS/ordens),
 * impressão tabulada (print).
 *
 * Observação: BST em disco tem baixa localidade (muitos seeks).
 * Para índices em produção, use B+ Tree. Aqui é didático.
 *
 * Compilar: gcc -O2 -std=c11 bst_disk.c -o bst_disk
 */

#include <stdio.h>       // I/O padrão (fopen, fread, fwrite, printf, perror, ...)
#include <stdlib.h>      // malloc, free, calloc, exit, ...
#include <stdint.h>      // tipos inteiros com tamanho fixo (uint32_t, int32_t, ...)
#include <string.h>      // memcpy, memset, strcmp, strncmp, memcmp, ...
#include <stdbool.h>     // tipo bool

#ifdef _WIN32
  #include <io.h>        // no Windows, para _commit/_fileno
  #define fsync _commit  // adaptar chamada fsync para Windows
#else
  #include <unistd.h>    // POSIX: fsync, fileno
#endif

/* ======================== Configurações gerais ======================= */

#define PAGE_SIZE       4096          // tamanho da página (4096 bytes)
#define MAGIC           "BSTDISK1"    // identificar o tipo de arquivo
                                      // ela lê a Metapage e identifica se é um arquivo .bst
typedef uint32_t page_id_t;           // maneira mais fácil de identificar as páginas
#define INVALID_PID ((page_id_t)0xFFFFFFFFu) // marca a ausência de um ID válido

/* ============================ Página 0 (meta) ======================== */

typedef struct MetaPage {
    char      magic[8];
    uint32_t page_size;     // esperado: 4096
    page_id_t root;          // pid da raiz (INVALID_PID quando vazia)
    page_id_t free_head;    // cabeça da free-list (INVALID_PID quando vazia)
    page_id_t next_page;    // próxima página
    uint8_t  reserved[PAGE_SIZE - (8 + 4 + 4 + 4 + 4)]; // preenche o restante até PAGE_SIZE
} MetaPage;
_Static_assert(sizeof(MetaPage) == PAGE_SIZE, "MetaPage != PAGE_SIZE");
// MetaPage ocupa exatamente uma página

/* ============================= Nó de árvore ========================== */
/* 1 página por nó (simples, com folga). Em produção, cabe muitos nós/pág. */


typedef struct NodePage {
    int32_t  used;           // 1 se está sendo usada
    int32_t  key;            // dado (chave)
    page_id_t left;          // filho esquerdo
    page_id_t right;         // filho direito
    page_id_t parent;        // pai
    uint8_t  padding[PAGE_SIZE - (4 + 4 + 4 + 4 + 4)]; // preenchimento para completar a página
} NodePage;

_Static_assert(sizeof(NodePage) == PAGE_SIZE, "NodePage != PAGE_SIZE");
// NodePage ocupa exatamente uma página.

/* =========================== Handle do arquivo ======================= */

typedef struct {
    FILE    *fp;         // ponteiro para o arquivo .bst
    MetaPage meta;       // cópia da Metapage em memória
} BstFile;

/* ============================== I/O básico =========================== */

static int read_page(BstFile *bf, page_id_t pid, void *buf, size_t sz) {
    if (fseek(bf->fp, (long)pid * PAGE_SIZE, SEEK_SET) != 0) return -1;
    // posiciona o ponteiro de arquivo na posição pid *PAGE_SIZE
    if (fread(buf, 1, sz, bf->fp) != sz) return -1;
    // lê sz bytes; se não conseguir ler dá erro e retorna -1
    return 0;
}

static int write_page(BstFile *bf, page_id_t pid, const void *buf, size_t sz) {
    if (fseek(bf->fp, (long)pid * PAGE_SIZE, SEEK_SET) != 0) return -1;// posiciona onde vai escrever
    if (fwrite(buf, 1, sz, bf->fp) != sz) return -1;// escreve
    fflush(bf->fp);
    #ifdef _WIN32
        fsync(fileno(bf->fp));
    #else
        fsync(fileno(bf->fp));
    #endif
    // força gravação no disco físico (garante persistência)
    return 0;
}

/* Aloca página: usa free list ou anexa no fim */

static int alloc_page(BstFile *bf, page_id_t *out_pid) {
    if (!out_pid) return -1; // saída obrigatória
    if (bf->meta.free_head != INVALID_PID) {
        *out_pid = bf->meta.free_head;
        NodePage np;
        if (read_page(bf, *out_pid, &np, sizeof(NodePage)) != 0) return -1;
        bf->meta.free_head = np.left; // usa campo 'left' como link da free-list
        // quando página livre, o campo 'left' armazena o próximo da lista livre
    } else {
        *out_pid = bf->meta.next_page++;
        // caso não tenha páginas livres, pega o next_page e incrementa
    }
    if (write_page(bf, 0, &bf->meta, sizeof(MetaPage)) != 0) return -1;
    // atualiza a metapágina no disco
    return 0;
}

/* Libera página: empilha na free list (usa campo 'left' como próximo livre) */

static int free_page(BstFile *bf, page_id_t pid) {
    NodePage np;
    memset(&np, 0, sizeof(np));      // zera estrutura
    np.left = bf->meta.free_head;    // 'left' passa a apontar para a antiga cabeça livre
    bf->meta.free_head = pid;        // cabeça da free-list agora é pid
    if (write_page(bf, pid, &np, sizeof(NodePage)) != 0) return -1;
    // grava a página "limpa" no arquivo com o link na left
    if (write_page(bf, 0, &bf->meta, sizeof(MetaPage)) != 0) return -1;
    // grava metapágina atualizada
    return 0;
}

/* =========================== Abrir/fechar arquivo ==================== */

static int bst_open(BstFile *bf, const char *path, bool create_if_missing) {
    memset(bf, 0, sizeof(*bf));            // zera a estrutura BstFile
    bf->fp = fopen(path, create_if_missing ? "w+b" : "r+b");
    // abre para leitura/escrita binária; se create_if_missing verdadeiro, usa w+b
    if (!bf->fp && !create_if_missing) {
        bf->fp = fopen(path, "w+b");
        create_if_missing = true;
    }
    // se falhou em abrir em r+b, tenta abrir em w+b e marca que está criando
    if (!bf->fp) { perror("fopen"); return -1; } // erro ao abrir/criar

    if (create_if_missing) {
        memset(&bf->meta, 0, sizeof(MetaPage));        // inicia metapage
        memcpy(bf->meta.magic, MAGIC, 8);              // escreve magic
        bf->meta.page_size = PAGE_SIZE;                // grava page size
        bf->meta.root      = INVALID_PID;              // árvore vazia
        bf->meta.free_head = INVALID_PID;              // lista livre vazia
        bf->meta.next_page = 1; // primeira página de nó será 1
        // primeira página de nó é 1, porque 0 é a de verificar se o arquivo é .bst

        if (write_page(bf, 0, &bf->meta, sizeof(MetaPage)) != 0) return -1;
        // grava a meta no disco
    } else {
        if (read_page(bf, 0, &bf->meta, sizeof(MetaPage)) != 0) return -1;
        // lê a metapage
        if (memcmp(bf->meta.magic, MAGIC, 8) != 0 || bf->meta.page_size != PAGE_SIZE) {
            fprintf(stderr, "Arquivo incompatível.\n");
            return -1;
        }
        // valida magic e page_size para garantir formatos compativeis
    }
    return 0;
}

static void bst_close(BstFile *bf) {
    if (!bf || !bf->fp) return;          // se já fechado não tem nada a fazer
    fseek(bf->fp, 0, SEEK_SET);          // posiciona no início
    fwrite(&bf->meta, 1, sizeof(MetaPage), bf->fp); // grava metapage
    fflush(bf->fp);
    #ifdef _WIN32
        fsync(fileno(bf->fp));
    #else
        fsync(fileno(bf->fp));
    #endif
    // força sincronização
    fclose(bf->fp); bf->fp = NULL;      // fecha e limpa ponteiro
}
// bst_close: garante que meta está persistida e fecha arquivo.

/* ============================== Helpers nó =========================== */

static int load_node(BstFile *bf, page_id_t pid, NodePage *out) {
    return read_page(bf, pid, out, sizeof(NodePage));
}
// load_node: lê a NodePage da página pid para out.

static int save_node(BstFile *bf, page_id_t pid, const NodePage *np) {
    return write_page(bf, pid, np, sizeof(NodePage));
}
// save_node: escreve a NodePage np na página pid.

static int new_node(BstFile *bf, int32_t key, page_id_t parent, page_id_t *out_pid) {
    page_id_t pid;
    if (alloc_page(bf, &pid) != 0) return -1;  // aloca página
    NodePage np;
    memset(&np, 0, sizeof(np));          // zera tudo
    np.used   = 1;                     // marca que está sendo usado
    np.key    = key;                     // seta chave
    np.left   = INVALID_PID;             // filhos inicialmente inválidos
    np.right  = INVALID_PID;
    np.parent = parent;                  // grava pid do pai
    if (save_node(bf, pid, &np) != 0) return -1; // persiste no disco
    if (out_pid) *out_pid = pid;          // retorna pid alocado
    return 0;
}

/* ============================ Busca/Inserção ========================= */

static int bst_search(BstFile *bf, int32_t key, page_id_t *out_pid) {
    page_id_t cur = bf->meta.root;       // começa na raiz
    NodePage np;
    while (cur != INVALID_PID) {         // enquanto houver nó para visitar
        if (load_node(bf, cur, &np) != 0) return -1; // lê nó atual
        if (key == np.key) { if (out_pid) *out_pid = cur; return 1; }
        // se achar a chave, retorna 1 e pid
        cur = (key < np.key) ? np.left : np.right;
        // decide ir para esquerda ou direita
    }
    return 0; // percorreu até folha e não encontrou
}
// bst_search: retorna 1 se achou (e pid opcional), 0 se não achou, -1 erro.

/* Inserção: navega até posição e cria página; atualiza link do pai. */
static int bst_insert(BstFile *bf, int32_t key) {
    if (bf->meta.root == INVALID_PID) {
        page_id_t rp;
        if (new_node(bf, key, INVALID_PID, &rp) != 0) return -1;
        bf->meta.root = rp;              // define raiz
        return write_page(bf, 0, &bf->meta, sizeof(MetaPage));
        // persiste metapage
    }

    page_id_t cur = bf->meta.root, parent = INVALID_PID; //começa na raiz
    NodePage np; //cria np
    bool go_left = false;

    while (cur != INVALID_PID) {
        if (load_node(bf, cur, &np) != 0) return -1;  // carrega nó atual
        if (key == np.key) return 0; // sem duplicata: no-op
        // se chave já existe, não insere
        parent = cur;                        // guarda pai antes de descer
        if (key < np.key) { go_left = true; cur = np.left; }
        else             { go_left = false; cur = np.right; }
        // escolhe direção e atualiza cur até encontrar um INVALID_PID
    }

    page_id_t child; // cria filho
    if (new_node(bf, key, parent, &child) != 0) return -1;
    // cria novo nó com parent

    // grava link no pai
    if (load_node(bf, parent, &np) != 0) return -1; // carrega nó pai
    if (go_left) np.left = child; else np.right = child; // conecta o filho
    if (save_node(bf, parent, &np) != 0) return -1; // persiste mudança no pai

    return 0;
}
// bst_insert: insere uma chave navegando do root até posição de folha, cria nó e atualiza pai.

/* ============================ Percursos/Print ======================== */

int i;
static void print_tabs(int n) { for (i=0;i<n;i++) printf("\t"); }
// imprime n tabulações

 // impressão tabulada (direita, raiz, esquerda)
static void bst_print_rec(BstFile *bf, page_id_t pid, int level) {
    if (pid == INVALID_PID) return;          // caso base: nó inexistente
    NodePage np;
    if (load_node(bf, pid, &np) != 0) return;  // carrega nó

    bst_print_rec(bf, np.right, level + 1);  // imprime subárvore direita (visto como topo)
    print_tabs(level);                       // identação de acordo com nível
    printf("%d (pid=%u)\n", np.key, pid);      // imprime chave e pid
    bst_print_rec(bf, np.left, level + 1);   // imprime subárvore esquerda
}
// bst_print_rec: imprime a árvore "de lado" (direita acima, esquerda abaixo).

static void bst_inorder(BstFile *bf, page_id_t pid) {
    if (pid == INVALID_PID) return;
    NodePage np; if (load_node(bf, pid, &np) != 0) return;
    bst_inorder(bf, np.left);
    printf("%d ", np.key);
    bst_inorder(bf, np.right);
}
// ordem em-ordem (esquerda, raiz, direita): imprime chaves ordenadas.

static void bst_preorder(BstFile *bf, page_id_t pid) {
    if (pid == INVALID_PID) return;
    NodePage np; if (load_node(bf, pid, &np) != 0) return;
    printf("%d ", np.key);
    bst_preorder(bf, np.left);
    bst_preorder(bf, np.right);
}
// pre-order (raiz, esquerda, direita).

static void bst_postorder(BstFile *bf, page_id_t pid) {
    if (pid == INVALID_PID) return;
    NodePage np; if (load_node(bf, pid, &np) != 0) return;
    bst_postorder(bf, np.left);
    bst_postorder(bf, np.right);
    printf("%d ", np.key);
}
// post-order (esquerda, direita, raiz).

static void bst_dfs(BstFile *bf) { bst_preorder(bf, bf->meta.root); }
// pequena wrapper para executar pré-ordem a partir da raiz.

// BFS com fila de page_id_t (em memória)
typedef struct QNode { page_id_t pid; struct QNode *next; } QNode; // nó de fila encadeada contendo pid
typedef struct { QNode *f,*r; } Queue; // fila com ponteiros para frente (f) e traseira (r)
static Queue* q_new(void){ Queue *q=malloc(sizeof(*q)); q->f=q->r=NULL; return q; } // cria nova fila alocada
static int q_empty(Queue *q){ return q->f==NULL; } // checa se fila vazia
static void q_push(Queue *q, page_id_t pid){
    QNode *n=malloc(sizeof(*n)); n->pid=pid; n->next=NULL;
    if(!q->r) q->f=q->r=n; else { q->r->next=n; q->r=n; }
}
// enfileira pid (insere no fim)
static page_id_t q_pop(Queue *q){
    if(!q->f) return INVALID_PID;
    QNode *n=q->f; page_id_t p=n->pid;
    q->f=n->next; if(!q->f) q->r=NULL; free(n); return p;
}
// desenfileira e retorna pid (ou INVALID_PID se vazia)
static void q_free(Queue *q){ while(!q_empty(q)) q_pop(q); free(q); }
// liberta a fila e todos os nós alocados

static void bst_bfs(BstFile *bf) {
    if (bf->meta.root == INVALID_PID) return;      // árvore vazia
    Queue *q = q_new();
    q_push(q, bf->meta.root);                      // começa enfileirando raiz
    while(!q_empty(q)) {
        page_id_t pid = q_pop(q);                  // pega próximo pid
        NodePage np; if (load_node(bf, pid, &np) != 0) continue;
        printf("%d ", np.key);                     // processa nó (imprime chave)
        if (np.left  != INVALID_PID) q_push(q, np.left);
        if (np.right != INVALID_PID) q_push(q, np.right);
        // enfileira filhos (se existirem)
    }
    q_free(q);                                   // limpa fila
}
// bfs: percurso em largura usando fila em memória (os pids são pequenos, fila cabe em RAM).

/* ============================ (Opcional) Remoção ===================== */
/* Não implementada aqui para manter o foco no armazenamento em disco.
 * Estratégia (se desejar implementar):
 * - localizar nó; 3 casos (0, 1 ou 2 filhos);
 * - caso 2 filhos: trocar por predecessor/sucessor (leitura/escrita por pid);
 * - atualizar links de pai/filho; opcionalmente reaproveitar página via free_page().
 */
// comentário explicando por que remoção foi omitida e estratégia geral.

/* ================================ CLI ================================= */

static void usage(void){
    puts("Comandos:");
    puts("  a <k>       -> adicionar chave k");
    puts("  s <k>       -> buscar k");
    puts("  print       -> arvore tabulada");
    puts("  inorder     -> percurso em-ordem");
    puts("  preorder    -> percurso pre-ordem");
    puts("  postorder   -> percurso pos-ordem");
    puts("  dfs         -> DFS (preorder)");
    puts("  bfs         -> BFS (largura)");
    puts("  q           -> sair");
}
// função que imprime o uso/ajuda do programa CLI.

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <arquivo.bst>\n", argv[0]);
        return 1;
    }
    // exige um argumento: caminho do arquivo .bst
    const char *path = argv[1];
    bool create = (fopen(path, "rb") == NULL);
    // tenta abrir em modo leitura para saber se o arquivo existe; se NULL, criaremos.
    // OBS: a chamada fopen aqui abre o arquivo (se existir) e não o fecha — isso é uma pequena ineficiência/bug potencial
    // (o código original confia que fopen(path,"rb")==NULL significa inexistência; melhor seria usar access() ou tentar abrir em r+b e checar)

    BstFile bf;
    if (bst_open(&bf, path, create) != 0) {
        fprintf(stderr, "Falha ao abrir/criar %s\n", path);
        return 1;
    }
    // abre ou cria o arquivo .bst e inicializa bf.meta

    printf("BST em disco %s (root=%s)\n", path,
              bf.meta.root==INVALID_PID ? "vazia" : "definida");
    usage();
    // informa status inicial e imprime comandos

    char line[128];
    while (1) {
        printf("> ");
        if (!fgets(line, sizeof(line), stdin)) break; // lê linha da entrada
        if (line[0]=='q') break;                      // comando q -> sair
        else if (line[0]=='a') {
            int k; if (sscanf(line, "a %d", &k)==1) {
                if (bst_insert(&bf, k)==0) printf("OK inseriu %d\n", k);
                else printf("Falha inserir %d\n", k);
            } else puts("uso: a <k>");
        } else if (line[0]=='s') {
            int k; if (sscanf(line, "s %d", &k)==1) {
                page_id_t pid; int r=bst_search(&bf,k,&pid);
                if (r<0) puts("erro busca");
                else if (r==0) printf("%d não encontrado\n", k);
                else printf("achou %d (pid=%u)\n", k, pid);
            } else puts("uso: s <k>");
        } else if (!strncmp(line, "print", 5)) {
            bst_print_rec(&bf, bf.meta.root, 0);
        } else if (!strncmp(line, "inorder", 7)) {
            bst_inorder(&bf, bf.meta.root); puts("");
        } else if (!strncmp(line, "preorder", 8)) {
            bst_preorder(&bf, bf.meta.root); puts("");
        } else if (!strncmp(line, "postorder", 9)) {
            bst_postorder(&bf, bf.meta.root); puts("");
        } else if (!strncmp(line, "dfs", 3)) {
            bst_dfs(&bf); puts("");
        } else if (!strncmp(line, "bfs", 3)) {
            bst_bfs(&bf); puts("");
        } else if (line[0]=='\n') {
            continue; // linha vazia, ignora
        } else {
            usage(); // comando desconhecido
        }
    }

    bst_close(&bf); // fecha arquivo persistindo meta
    return 0;
}
