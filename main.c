#include <stdio.h>
#include <stdlib.h>

#define ARQ_NOME "estoque_emergencia.txt" //define uma constante com o nome do arquivo texto do estoque

typedef struct { //inicia a definicao de uma estrutura
    int id; //guarda o codigo identificador numerico do item 
    char nome[40]; //vetor de caracteres com o nome do suprimento
    int qtd; //guarda a quantidade inteira disponivel no estoque
    char unid[15]; //vetor de caracteres com a unidade de medida
} item_estoque; //finaliza a struct com o nome ItemEstoque

int soma_recursiva(item_estoque *v, int n, int i) { //funcao recursiva que soma as quantidades do vetor v
    if (i >= n) return 0;       //quando o indice i chega ao total n, retorna 0 e para a recursao
    return v[i].qtd + soma_recursiva(v, n, i + 1); } //soma qtd do item atual e chama a funcao para o proximo indice

item_estoque* adicionar(item_estoque *v, int *n, int *prox_id) { //adiciona um item no vetor dinamico usando ponteiros
    item_estoque *temp = realloc(v, ((*n) + 1) * sizeof(item_estoque)); //tenta alocar espaco para mais 1 struct ItemEstoque
    if (temp == NULL) { //verifica se houve falha na realocacao de memoria
        printf("erro de memoria\n"); //exibe mensagem caso falte memoria
        return v; } //retorna o ponteiro original sem perder os itens anteriores e encerra a verificacao de erro 
    v = temp; //atualiza o ponteiro v com o novo bloco de memoria alocada

   item_estoque *it = &v[*n]; //cria um ponteiro apontando para a nova posicao no fim do vetor
    it->id = (*prox_id)++; //atribui o id atual ao novo item e aumenta prox_id em 1

    printf("\nNome do item (utilize _ no lugar do espaço): "); //solicita o nome do suprimento
    scanf("%39s", it->nome); //le o nome (ate 39 caracteres) e guarda no campo nome
    printf("Quantidade: "); //solicita a quantidade do item
    scanf("%d", &it->qtd); //le um inteiro e guarda no endereco do campo qtd
    printf("Unidade (ex.: litros, sacos, kgs): "); //solicita a unidade de medida
    scanf("%14s", it->unid); //le a unidade (ate 14 caracteres) e guarda no campo unid

    (*n)++; //incrementa em 1 o total de itens cadastrados via ponteiro
    return v; } //retorna o ponteiro do vetor atualizado para a funcao main e encerra a funcao adicionar

void listar(item_estoque *v, int n) { //funcao que exibe os itens cadastrados e o total somado
    if (n == 0) { //verifica se nao existem itens cadastrados
        printf("\nnenhum item cadastrado\n"); //informa que o estoque esta vazio
        return; } //encerra a verificacao de estoque vazio
        
    printf("\n--- ESTOQUE DE EMERGENCIA ---\n");
    for (int i = 0; i < n; i++) { //percorre todas as posicoes do vetor de 0 ate n - 1
        printf("ID %d | %s | Quantidade: %d %s\n", v[i].id, v[i].nome, v[i].qtd, v[i].unid); } //mostra dados do item
}

void salvar(item_estoque *v, int n) { //funcao que grava os dados do estoque em um arquivo texto
    FILE *f = fopen(ARQ_NOME, "w"); //abre o arquivo texto no modo escrita
    if (f == NULL) { //verifica se houve erro ao abrir ou criar o arquivo
        printf("erro ao abrir arquivo para salvar\n");
        return; } //sai da funcao sem tentar gravar e encerra a verificacao de abertura
        
    fprintf(f, "%d\n", n); //escreve na primeira linha do arquivo a quantidade total de itens
    for (int i = 0; i < n; i++) { //percorre todos os itens armazenados no vetor
        fprintf(f, "%d %s %d %s\n", v[i].id, v[i].nome, v[i].qtd, v[i].unid); }//grava cada item no arquivo e encerra o laço for
    fclose(f); //fecha o arquivo e garante que os dados fiquem salvos no disco
    printf("salvo em %s\n", ARQ_NOME); } //confirma que o salvamento foi concluido e encerra a funçao salvar

item_estoque* carregar(item_estoque *v, int *n, int *prox_id) { //carrega itens do arquivo texto para a memoria
    FILE *f = fopen(ARQ_NOME, "r"); //abre o arquivo texto no modo leitura
    if (f == NULL) return v; //se o arquivo ainda nao existe, retorna v sem erro

    int qtd_arq = 0; //variavel para guardar quantos itens o arquivo informa ter
    if (fscanf(f, "%d", &qtd_arq) != 1 || qtd_arq <= 0) { //le o total e verifica se e um numero valido > 0
        fclose(f); //fecha o arquivo antes de retornar
        return v; } //retorna v sem alterar nada e encerra a validacao do cabecalho

    free(v); //libera qualquer memoria alocada anteriormente antes de carregar
    v = malloc(qtd_arq * sizeof(item_estoque)); //aloca dinamicamente memoria para qtd_arq itens
    if (v == NULL) { //verifica se o malloc falhou por falta de memoria
        fclose(f); //fecha o arquivo
        *n = 0; //mantem total de itens em 0 
        return NULL; } //rtorna NULL indicando falha na alocacao

    *n = 0; //reinicia o contador de itens carregados
    *prox_id = 1;  //reinicia o controle de proximo id
    for (int i = 0; i < qtd_arq; i++) { //rpete a leitura para cada item esperado no arquivo 
        item_estoque aux; //struct auxiliar temporaria para ler os dados de um item 
        if (fscanf(f, "%d %39s %d %14s", &aux.id, aux.nome, &aux.qtd, aux.unid) == 4) { //le os 4 campos
            v[*n] = aux; //copia a struct lida para a posicao atual do vetor dinamico
            if (aux.id >= *prox_id) *prox_id = aux.id + 1; //garante proximo id maior que os existentes
            (*n)++; } //incrementa o total de itens carregados com sucesso
    }                           
    fclose(f); //fecha o arquivo
    printf("carregados %d item(ns) de %s\n", *n, ARQ_NOME); //informa quantos itens foram carregados
    return v; }  //retorna o ponteiro do vetor dinamico preenchido 

int main(void) { //funcao principal onde a execucao do programa comeca
    item_estoque *estoque = NULL; //ponteiro principal do vetor dinamico, iniciado em NULL
    int total = 0, prox_id = 1, op = -1; //inicializa total de itens, proximo id e opcao do menu

    estoque = carregar(estoque, &total, &prox_id); //carrega itens salvos do arquivo ao iniciar

    while (op != 0) { //repete o menu enquanto a opcao digitada for diferente de 0
        printf("\n1-Adicionar | 2-Listar | 3-Salvar | 0-Sair: "); 
        scanf("%d", &op); //le a opcao escolhida pelo usuario
        if (op == 1) estoque = adicionar(estoque, &total, &prox_id); //chama adicionar se escolher 1
        else if (op == 2) listar(estoque, total); //chama listar se escolher 2
        else if (op == 3) salvar(estoque, total); //chama salvar se escolher 3 
        else if (op == 0) salvar(estoque, total); } //salva antes de sair se escolher 0

    free(estoque); //libera toda a memoria alocada dinamicamente antes de encerrar
    return (0); }