#include <stdio.h>
#include <stdlib.h> // rand() ve srand() icin
#include <time.h>   // time() fonksiyonu icin
void Print_table();
void substitution();
void scroll();
void explode();

int sum_exp = 0; // bunlari diger fonksiyonlarin icinde direkt kullanabilmek için en üstte kullandim.
int sum_sub = 0;
int exploding = 1; // yana veya üst üste yeterli sayıda eleman bulunmamadiginda kullaniciya yeterli sayıda eleman yok tekrar deneyin demek icin kulllandım.

int main()
{
    char characters[] = {'*', '/', '+', '%', '0'};
    char game_board[20][20];
    int character_count, random_index;
    int i, j, N, M;
    int game_mod, choice, full_row, cont;

    printf("oyun tahtasinin boyutlarini giriniz:\n ");
    printf("N:");
    scanf("%d", &N);

    full_row = N - N / 2; /* yankdaki islemin sebebi c dilinde tek sayilarin bolum sonucunda cikan rasyonel sayidan kucuk olan ilk tam sayiya yuvarlanmasi
                         sonucunda kodun cift satir sayisinda farkli tek sati sayisinda farkli calsimasi. Bu durumu bir full_row degiskeni tutarak cozdum */
    printf("M: ");
    scanf("%d", &M);

    printf("oyun modu icin 1 kontrol modu icin 2'yi seciniz: ");
    scanf("%d", &game_mod);

    if (game_mod == 1)
    {
        printf("Toplam Yapilan Yer Degistirme: %d\n", sum_sub);
        printf("Toplam Patlatilan Element: %d\n\n", sum_exp);
        for (i = 0; i < full_row; i++)
        {
            for (j = 0; j < M; j++)
            {
                game_board[i][j] = ' ';
            }
        }
        for (i = full_row; i < N; i++)
        {
            for (j = 0; j < M; j++)
            {
                character_count = 5;
                random_index = rand() % character_count;
                game_board[i][j] = characters[random_index];
            }
        }
        Print_table(game_board, N, M);

        cont = 0;
        do
        {
            printf("yer degistirme icin 1 patlatma icin 2 oyunu sonlandirmak icin 3 giriniz: ");
            scanf("%d", &choice);
            if (choice == 1)
            {
                substitution(game_board);
                printf("Toplam Yapilan Yer Degistirme: %d\n", sum_sub);
                printf("Toplam Patlatilan Element: %d\n\n", sum_exp);
                system("cls");
                printf("Toplam Yapilan Yer Degistirme: %d\n", sum_sub);
                printf("Toplam Patlatilan Element: %d\n\n", sum_exp);
                Print_table(game_board, N, M);
                printf("\n");
                printf("  <><><><><><><><><><><><><> \n");
                printf("\n");
                scroll(game_board, N, M);
                Print_table(game_board, N, M);
                i = 0;
                while (cont == 0 && i < N)
                {
                    if (game_board[0][i] != ' ')
                    {
                        cont = 1;
                    }
                    i++;
                }
            }
            else if (choice == 2)
            {
                explode(game_board);
                system("cls");
                if (exploding == 0)
                {
                    printf("patlatmak icin yeterli sayida yan yana eleman bulunmamakta ! \n");
                    printf("lutfen tekrar deneyiniz \n\n");
                }
                printf("Toplam Yapilan Yer Degistirme: %d\n", sum_sub);
                printf("Toplam Patlatilan Element: %d\n\n", sum_exp);
                Print_table(game_board, N, M);
            }
            else if (choice == 3)
            {
                cont = 1;
            }
            else
            {
                printf("Hatali bir deger girdiniz lutfen tekrar deneyiniz \n ");
            }
        } while (cont == 0);
        printf("Oyun sonlandi !!");
    }
    else
    {
        printf("yerlestirmek istediginiz elemanlari tek tek giriniz: ");
        for (i = full_row; i < N; i++)
        {
            for (j = 0; j < M; j++)
            {
                scanf(" %c", &game_board[i][j]);
            }
        }
        for (i = 0; i < full_row; i++)
        {
            for (j = 0; j < M; j++)
            {
                game_board[i][j] = ' ';
            }
        }
        printf("Toplam Yapilan Yer Degistirme: %d\n", sum_sub);
        printf("Toplam Patlatilan Element: %d\n\n", sum_exp);
        Print_table(game_board, N, M);
        cont = 0;
        do
        {
            printf("yer degistirme icin 1 patlatma icin 2 oyunu sonlandirmak icin 3 giriniz:  ");
            scanf("%d", &choice);
            if (choice == 1)
            {
                substitution(game_board);
                printf("Toplam Yapilan Yer Degistirme: %d\n", sum_sub);
                printf("Toplam Patlatilan Element: %d\n\n", sum_exp);
                Print_table(game_board, N, M);
                printf("\n");
                printf("  <><><><><><><><><><><><><> \n");
                printf("\n");
                scroll(game_board, N, M);
                Print_table(game_board, N, M);
                i = 0;
                while (cont == 0 && i < N)
                {
                    if (game_board[0][i] != ' ')
                    {
                        cont = 1;
                    }
                    i++;
                }
            }
            else if (choice == 2)
            {
                explode(game_board);
                printf("Toplam Yapilan Yer Degistirme: %d\n", sum_sub);
                printf("Toplam Patlatilan Element: %d\n\n", sum_exp);
                Print_table(game_board, N, M);
            }
            else
            {
                cont = 1;
            }
        } while (cont == 0);
        printf("Oyun sonlandi !!");
    }

    return 0;
}

void Print_table(char matrix[20][20], int N, int M) // yazdirma kodunu yazdigim fonksiyon
{
    int i, j, k;

    printf("   ");
    for (k = 0; k < M; k++)
    {
        printf(" %2d ", k + 1);
    }
    printf("\n");
    printf("   ");
    for (k = 0; k < M; k++)
    {
        printf("+---");
    }
    printf("+");
    printf("\n");
    for (i = 0; i < N; i++)
    {
        printf("%2d ", i + 1);
        printf("|");
        for (j = 0; j < M; j++)
        {
            printf(" %c |", matrix[i][j]);
        }
        printf("\n");
        printf("   ");
        for (k = 0; k < M; k++)
        {
            printf("+---");
        }
        printf("+");
        printf("\n");
    }
}
void substitution(char Matrix[20][20]) // yer degistirme kodunu yazdigim fonksiyon
{
    int x1, x2, y1, y2;
    char prevent;
    int cont_sub;
    sum_sub++;

    do
    {
    	cont_sub=1;
        printf("degistirmek istediginiz elemanlarin konumunu giriniz: ");
        printf("(x1,y1): ");
        scanf("%d %d", &x1, &y1);
        printf("(x2,y2): ");
        scanf("%d %d", &x2, &y2);
        if (x2 != x1) // verilen elemanlarin yan yana olup olmadigini kontrol eden kisim
        {
            printf("hatali konum girdiniz!! Tekrar deneyiniz\n ");
            cont_sub = 0;
        }
        else if (y2 - 1 != y1 && y2 + 1 != y1)
        {
            printf("hatali konum girdiniz!! Tekrar deneyiniz\n ");
            cont_sub = 0;
        }
        else if (Matrix[x1 - 1][y1 - 1] == ' ' || Matrix[x2 - 1][y2 - 1] == ' ') // verilen elemanlarin bos kisimdan olup olmadigini kontrol eden kisim
        {
            printf("hatali konum girdiniz!! Tekrar deneyiniz\n ");
            cont_sub = 0;
        }
        else if (Matrix[x1 - 1][y1 - 1] == Matrix[x2 - 1][y2 - 1]) // verilen elemanlarin ayni olup olmadigini kontrol eden kisim
        {
            printf("hatali konum girdiniz!! Tekrar deneyiniz\n ");
            cont_sub = 0;
        }

    } while (cont_sub == 0);

    prevent = Matrix[x1 - 1][y1 - 1];
    Matrix[x1 - 1][y1 - 1] = Matrix[x2 - 1][y2 - 1];
    Matrix[x2 - 1][y2 - 1] = prevent;
}
void scroll(char Matrix[20][20], int N, int M) // kaydirma kodunu yazdigim fonksiyon
{
    int character_count, random_index;
    int i, j;
    char characters[] = {'*', '/', '+', '%', '0'};
    srand(time(NULL));
    for (i = 0; i < N - 1; i++)
    {
        for (j = 0; j < M; j++)
        {
            Matrix[i][j] = Matrix[i + 1][j];
        }
    }
    character_count = 5;
    for (i = 0; i < M; i++)
    {
        random_index = rand() % character_count;
        Matrix[N - 1][i] = characters[random_index];
    }
}
void explode(char Matrix[20][20]) // patlatma kodunu yazdigim fonksiyon
{
    char target, axis;
    int row_length, column_length;
    int x1, y1, i, j, k;

    printf("patlatmak istediginiz elemanlardan sol ust kosedekinin koordinatlarini giriniz: ");
    scanf("%d %d", &x1, &y1);

    target = Matrix[x1 - 1][y1 - 1];
    row_length = 0;
    i = x1 - 1;
    j = y1 - 1;
    exploding = 1;
    while (target != ' ' && target == Matrix[i][j])
    {
        row_length = row_length + 1;
        j++;
    }
    column_length = 0;
    while (target != ' ' && target == Matrix[i][y1 - 1])
    {
        column_length++;
        i++;
    }
    if (row_length >= 3 && row_length == column_length)
    {
        printf("patlatmak istediginiz ekseni seciniz: (yatay: y | dikey: d)\n ");
        scanf(" %c", &axis);
        if (axis == 'y')
        {
            for (i = y1 - 1; i < y1 + row_length - 1; i++)
            {
                j = x1 - 1;
                while (Matrix[j][i] != ' ')
                {
                    Matrix[j][i] = Matrix[j - 1][i];
                    j--;
                }
            }
            sum_exp = sum_exp + row_length;
        }
        else if (axis == 'd')
        {
            i = x1 - 1;
            while (Matrix[i][y1 - 1] != ' ')
            {
                for (k = x1 - 1; k <= x1 - 1 + column_length; k++)
                {
                    Matrix[k][y1 - 1] = Matrix[k - 1][y1 - 1];
                }
                i--;
            }
            sum_exp = sum_exp + column_length;
        }
    }
    else if (row_length >= 3 && row_length > column_length)
    {
        for (i = y1 - 1; i < y1 + row_length - 1; i++)
        {
            j = x1 - 1;
            while (Matrix[j][i] != ' ')
            {
                Matrix[j][i] = Matrix[j - 1][i];
                j--;
            }
        }
        sum_exp = sum_exp + row_length;
    }
    else if (column_length >= 3 && row_length < column_length)
    {
        i = x1 - 1;
        while (Matrix[i][y1 - 1] != ' ')
        {
            for (k = i; k <= i - 1 + column_length; k++)
            {
                Matrix[k][y1 - 1] = Matrix[k - 1][y1 - 1];
            }
            i--;
        }
        sum_exp = sum_exp + column_length;
    }
    else
    {
        exploding = 0;
    }
}
