#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int opcao;
    int i = 0;
    FILE *arquivo;

    #ifdef _WIN32
    const char* LIMPAR_TELA = "cls"; 
    #else
    const char* LIMPAR_TELA = "clear";
    #endif

    struct alunos {
        int matricula;
        char nome[50];
        int idade;
        float nota1;
        float nota2;
        float resultado;
    } alunos[80];

    arquivo = fopen("alunos.dat", "rb");
    if (arquivo != NULL) {
        while (i < 80 && fread(&alunos[i], sizeof(struct alunos), 1, arquivo) == 1) {
            i++;
        }
        fclose(arquivo);
    }
// --------------------------------------------------------------------
    do {
        system(LIMPAR_TELA);
        printf("----------- Menu do Professor ----------- \n");
        printf("1. Cadastrar aluno\n");
        printf("2. Visualizar alunos\n");
        printf("3. Sair\n");
        printf("----------------------------------------- \n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
// --------------------------------------------------------------------
        if (opcao == 1) {
            system(LIMPAR_TELA);
            if (i >= 80) {
                printf("Limite de alunos atingido.\n");
            } else {
                alunos[i].nota1 = 0.0; alunos[i].nota2 = 0.0; alunos[i].resultado = 0.0;
                int maior = 0;
                for (int j = 0; j < i; j++) {
                    if (alunos[j].matricula > maior) {
                        maior = alunos[j].matricula;
                    }
                }
                alunos[i].matricula = maior + 1;
                printf("Digite o nome completo do aluno: ");
                scanf(" %49[^\n]", alunos[i].nome);
                printf("Digite a idade do aluno: ");
                scanf("%d", &alunos[i].idade);
                printf("Matrícula do aluno: %d\n", alunos[i].matricula);
                printf("\nAluno cadastrado com sucesso!\n");

                arquivo = fopen("alunos.dat", "ab");
                if (arquivo == NULL) {
                    printf("Erro ao abrir o arquivo.\n");
                } else {
                    fwrite(&alunos[i], sizeof(struct alunos), 1, arquivo);
                    fclose(arquivo);
                }
                i++;

                printf("\nPressione Enter para voltar ao menu...");
                getchar();
                getchar();
                
            }


// --------------------------------------------------------------------
        } else if (opcao == 2) {
            system(LIMPAR_TELA);
            int subopcao = 0;
            if (i == 0) {
                printf("Nenhum aluno cadastrado.\n");
                printf("Pressione Enter para voltar ao menu...");
                getchar();
                getchar();
            } else {
                printf("------------Lista de alunos ------------\n");
                for (int j = 0; j < i; j++) {
                    alunos[j].resultado = ((alunos[j].nota1 + alunos[j].nota2)/ 2);   
                    printf("Matrícula: %d | Nome: %s | Idade: %d | N1: %.2f | N2: %.2f | Média: %.1f ", alunos[j].matricula, alunos[j].nome, alunos[j].idade, alunos[j].nota1, alunos[j].nota2, alunos[j].resultado);
                    if(alunos[j].resultado >= 7.0){
                        printf(" >>>>>>>>>>>> Aprovado\n");
                    } else {
                        printf(" >>>>>>>>>>>> Reprovado\n");
                    }
                }
                printf("----------------------------------------\n");
                printf("1. Modifique os dados de um aluno\n");
                printf("2. Modifique as notas de um aluno\n");
                printf("3. Apague os dados de um aluno\n");
                printf("4. Voltar ao menu principal\n");
                printf("\nEscolha uma opção: ");
                scanf("%d", &subopcao);
            }
// --------------------------------------------------------------------
            if (subopcao == 1) {
                system(LIMPAR_TELA);
                int matricula;
                printf("Digite a matrícula do aluno que deseja modificar: ");
                scanf("%d", &matricula);
                int encontrado = 0;
                for (int j = 0; j < i; j++) {
                    if (alunos[j].matricula == matricula) {
                        encontrado = 1;
                        printf("Digite o novo nome completo do aluno: ");
                        scanf(" %49[^\n]", alunos[j].nome);
                        printf("Digite a nova idade do aluno: ");
                        scanf("%d", &alunos[j].idade);
                        printf("Aluno modificado com sucesso!\n");
                        arquivo = fopen("alunos.dat", "wb");
                        if (arquivo == NULL) {
                            printf("Erro ao abrir o arquivo.\n");
                        } else {
                            fwrite(alunos, sizeof(struct alunos), i, arquivo);
                            fclose(arquivo);
                        }
                        printf("Pressione Enter para voltar ao menu...");
                        getchar();
                        getchar();
                        
                    }
                }
                if (!encontrado) {
                    system(LIMPAR_TELA);
                    printf("----------------------------------------\n");
                    printf("Aluno com matrícula %d não encontrado.\n", matricula);
                    printf("----------------------------------------\n");
                    printf("Pressione Enter para voltar ao menu...");
                    getchar();
                    getchar();
                    
                } 
// --------------------------------------------------------------------
            } else if (subopcao == 2) {
                system(LIMPAR_TELA);
                int matricula;
                printf("Digite a matrícula do aluno que deseja modificar as notas: ");
                scanf("%d", &matricula);
                int encontrado = 0;
                for (int j = 0; j < i; j++) {
                    if (alunos[j].matricula == matricula) {
                        encontrado = 1;
                        printf("Digite a nota do aluno no primeiro semestre: ");
                        scanf("%f", &alunos[j].nota1);
                        printf("Digite a nota do aluno no segundo semestre: ");
                        scanf("%f", &alunos[j].nota2);
                        alunos[j].resultado = ((alunos[j].nota1 + alunos[j].nota2) / 2);
                        printf("Notas modificadas com sucesso!\n");
                        arquivo = fopen("alunos.dat", "wb");
                        if (arquivo == NULL) {
                            printf("Erro ao abrir o arquivo.\n");
                        } else {
                            fwrite(alunos, sizeof(struct alunos), i, arquivo);
                            fclose(arquivo);
                        }
                        printf("Pressione Enter para voltar ao menu...");
                        getchar();
                        getchar();
                        
                    }
                }
                if (!encontrado) {
                    system(LIMPAR_TELA);
                    printf("----------------------------------------\n");
                    printf("Aluno com matrícula %d não encontrado.\n", matricula);
                    printf("----------------------------------------\n");
                    printf("Pressione Enter para voltar ao menu...");
                    getchar();
                    getchar();
                    
                }
// --------------------------------------------------------------------
            } else if (subopcao == 3) {
                system(LIMPAR_TELA);
                int matricula;
                printf("Digite a matrícula do aluno que deseja apagar: ");
                scanf("%d", &matricula);
                int encontrado = 0;
                for (int j = 0; j < i; j++) {
                    if (alunos[j].matricula == matricula) {
                        encontrado = 1;
                        for (int k = j; k < i - 1; k++) {
                            alunos[k] = alunos[k + 1];
                        }
                        i--;
                        system(LIMPAR_TELA);
                        printf("Aluno apagado com sucesso!\n");
                        arquivo = fopen("alunos.dat", "wb");
                        if (arquivo == NULL) {
                            printf("Erro ao abrir o arquivo.\n");
                        } else {
                            fwrite(alunos, sizeof(struct alunos), i, arquivo);
                            fclose(arquivo);
                        }
                        printf("Pressione Enter para voltar ao menu...");
                        getchar();
                        getchar();
                        
                    }
                }
                if (!encontrado) {
                    system(LIMPAR_TELA);
                    printf("----------------------------------------\n");
                    printf("Aluno com matrícula %d não encontrado.\n", matricula);
                    printf("----------------------------------------\n");
                    printf("Pressione Enter para voltar ao menu...");
                    getchar();
                    getchar();
                    
                }
// --------------------------------------------------------------------
            } else if (subopcao == 4) {
            continue; 
            }
        }

// --------------------------------------------------------------------
    } while (opcao != 3);

    return 0;
}