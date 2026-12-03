#include <stdio.h>
#include <stdlib.h>

int main() {
int opcao;
int i = 0;
FILE *arquivo;
    struct alunos {
        int matricula;
        char nome[50];
        int idade;
        float nota1;
        float nota2;
    } alunos[80];

    arquivo = fopen("alunos.txt", "r");
    if (arquivo != NULL) {
        while (i < 80 && fscanf(arquivo, "%d;%49[^;];%d;%f;%f\n",
         &alunos[i].matricula,
          alunos[i].nome,
         &alunos[i].idade,
         &alunos[i].nota1,
         &alunos[i].nota2) == 5) {
            i++;
        }
        fclose(arquivo);

}
    do {
        system("cls");   
        printf("----------- Menu do Professor ----------- \n");
        printf("1. Cadastrar aluno\n");
        printf("2. Visualizar alunos\n");
        printf("3. Sair\n");
        printf("----------------------------------------- \n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            system("cls");

            if (i >= 80) {
                printf("Limite de alunos atingido.\n");
            } else {
                alunos[i].matricula = i + 1;

                printf("Digite o nome do aluno: ");
                scanf("%49s", alunos[i].nome);
                printf("Digite a idade do aluno: ");
                scanf("%d", &alunos[i].idade);
                printf("Digite a nota 1 do aluno: ");
                scanf("%f", &alunos[i].nota1);
                printf("Digite a nota 2 do aluno: ");
                scanf("%f", &alunos[i].nota2);
                printf("Matrícula do aluno: %d\n", alunos[i].matricula);
                printf("\nAluno cadastrado com sucesso!\n");

                arquivo = fopen("alunos.txt", "a");
                if (arquivo == NULL) {
                    printf("Erro ao abrir o arquivo.\n");
                } else {
                    fprintf(arquivo, "%d;%s;%d;%.2f;%.2f\n",
                            alunos[i].matricula,
                            alunos[i].nome,
                            alunos[i].idade,
                            alunos[i].nota1,
                            alunos[i].nota2);
                    fclose(arquivo);
                }

                i++;
                printf("\nPressione Enter para voltar ao menu...");
                getchar();
                getchar();
            }
        }
    } while (opcao != 3);
    return 0;
}
