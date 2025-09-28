#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool is_game_won(int* piles, int num_piles)
{
    for(int i = 0; i < num_piles; i++) {
        if(piles[i] != 0) {
            return false;
        }
    }
    return true;
}

void player_move(int* piles, int num_piles)
{
    int nim_sum = 0;
    for(int i = 0; i < num_piles; i++) {
        nim_sum ^= piles[i];
    }

    for(int i = 0; i < num_piles; i++) {
        int new_value = nim_sum ^ piles[i];
        if(new_value < piles[i]) {
            printf("Change pile %d to %d\n", i + 1, new_value);
            piles[i] = new_value;
            return;
        }
    }

    printf("Should not have reached this statement :(\n");
}

void record_computer_move(int* piles)
{
    int changed_pile;

    printf("Which pile did the computer change? Pile: ");
    scanf("%d", &changed_pile);

    printf("New pile value: ");
    scanf("%d", &piles[changed_pile - 1]);
}

int main()
{
    int num_piles;
    printf("Number of piles: ");
    scanf("%d", &num_piles);

    int* piles = (int*)malloc(num_piles * sizeof(int));

    for(int i = 0; i < num_piles; i++) {
        printf("Value of pile %d: ", i + 1);
        scanf("%d", &piles[i]);
    }

    while(true) {
        player_move(piles, num_piles);
        if(is_game_won(piles, num_piles)) {
            break;
        }

        record_computer_move(piles);
        if(is_game_won(piles, num_piles)) {
            break;
        }
    }

}
