#include "hof.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include <memory.h>


/**
 * Load hall of fame from the file
 * @return the number of loaded entries or 0, if there was error in loading
 */
int read_scores(char *filename, Player *list_of_players) {
    assert(filename != NULL);
    assert(list_of_players != NULL);
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        return 0;
    }
    int index_of_player = 0;
    while (fscanf(file, "%s %d", list_of_players[index_of_player].name,
                  &list_of_players[index_of_player].score) != EOF
           && index_of_player < PLAYERS_LIMIT) {

        index_of_player++;
    }

    fclose(file);
    return index_of_player;
}


/**
 * Save the hall of fame array to the file
 */
void save_scores(char *filename, Player *list_of_players, const int size) {
    assert(filename != NULL);
    assert(list_of_players != NULL);
    FILE *file = fopen(filename, "w");

    if (file == NULL) { return; }
    for (int i = 0; i < size; i++) {
        if (i < PLAYERS_LIMIT) {
            fprintf(file, "%s %d\n", list_of_players[i].name, list_of_players[i].score);
        }
    }
    fclose(file);
}


/**
 * Add Player to the hall of fame array
 * @return true, if Player (entry) was added to the list, false otherwise
 */
bool add_player_to_list(Player list_of_players[], int* size_of_list, const Player player) {
	assert(list_of_players != NULL && size_of_list != NULL);

	if ((*size_of_list) < PLAYERS_LIMIT && strlen(player.name) > 0) {
		{
			Player topPlayer = list_of_players[0];
			list_of_players[0] = player;
			list_of_players[*size_of_list] = topPlayer;
		}
		++(*size_of_list);

		int* pIndexArray = (int*)malloc(sizeof(int) * (size_t)(*size_of_list));
		memset(pIndexArray, 0, sizeof(int) * (size_t)(*size_of_list));

		for (int i = 0; i < (*size_of_list); ++i) {
			for (int j = 0; j < (*size_of_list); ++j) {
				if (i == j)
					continue;

				if (list_of_players[i].score < list_of_players[j].score)
					++pIndexArray[i];
			}
		}

		Player* pSortedPlayerList = (Player*)malloc(sizeof(Player) * (size_t)(*size_of_list));
		memset(pSortedPlayerList, 0, sizeof(Player) * (size_t)(*size_of_list));

		for (int i = 0; i < (*size_of_list); ++i) {
			while (strlen(pSortedPlayerList[pIndexArray[i]].name) > 0)
				++pIndexArray[i];

			pSortedPlayerList[pIndexArray[i]] = list_of_players[i];
		}

		memcpy(list_of_players, pSortedPlayerList, sizeof(Player) * (size_t)(*size_of_list));

		free(pSortedPlayerList);
		free(pIndexArray);
	}
	else {
		return false;
	}

	return true;
}