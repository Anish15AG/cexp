#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 50

typedef struct {
    char lhs;
    char rhs[20];
} Production;

Production prod[MAX];
int n;

// LR(0) items
char items[50][50][20];
int item_count[50];
int states = 0;

// transitions
int trans_from[100], trans_to[100];
char trans_symbol[100];
int trans_count = 0;

// check duplicate item
int exists(int state, char *str) {
    for (int i = 0; i < item_count[state]; i++) {
        if (strcmp(items[state][i], str) == 0)
            return 1;
    }
    return 0;
}

// add item
void add_item(int state, char *str) {
    if (!exists(state, str)) {
        strcpy(items[state][item_count[state]++], str);
    }
}

// closure
void closure(int state) {
    int changed;
    do {
        changed = 0;

        for (int i = 0; i < item_count[state]; i++) {
            char *dot = strchr(items[state][i], '.');

            if (dot && isupper(*(dot + 1))) {
                char B = *(dot + 1);

                for (int j = 0; j < n; j++) {
                    if (prod[j].lhs == B) {
                        char new_item[20];
                        sprintf(new_item, "%c->.%s", B, prod[j].rhs);

                        if (!exists(state, new_item)) {
                            add_item(state, new_item);
                            changed = 1;
                        }
                    }
                }
            }
        }
    } while (changed);
}

// goto
int goto_state(int state, char symbol) {
    int new_state = states;
    item_count[new_state] = 0;

    for (int i = 0; i < item_count[state]; i++) {
        char temp[20];
        strcpy(temp, items[state][i]);

        char *dot = strchr(temp, '.');

        if (dot && *(dot + 1) == symbol) {
            char t = *(dot + 1);
            *dot = t;
            *(dot + 1) = '.';

            add_item(new_state, temp);
        }
    }

    if (item_count[new_state] == 0)
        return -1;

    closure(new_state);
    return new_state;
}

// compare states
int same_state(int s1, int s2) {
    if (item_count[s1] != item_count[s2])
        return 0;

    for (int i = 0; i < item_count[s1]; i++) {
        if (!exists(s2, items[s1][i]))
            return 0;
    }
    return 1;
}

int main() {

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions (e.g. S->AA):\n");

    char temp[20];

    for (int i = 0; i < n; i++) {
        scanf("%s", temp);

        prod[i].lhs = temp[0];

        char *arrow = strstr(temp, "->");

        if (arrow)
            strcpy(prod[i].rhs, arrow + 2);
        else {
            printf("Invalid format!\n");
            return 0;
        }
    }

    // numbering
    printf("\n1. Numbering the productions:\n");
    for (int i = 0; i < n; i++) {
        printf("%d. %c -> %s\n", i + 1, prod[i].lhs, prod[i].rhs);
    }

    // augment grammar
    for (int i = n; i > 0; i--) {
        prod[i] = prod[i - 1];
    }

    prod[0].lhs = 'Z';
    prod[0].rhs[0] = prod[1].lhs;
    prod[0].rhs[1] = '\0';
    n++;

    printf("\n2. Augmented Grammar:\n");
    printf("Z' -> %s\n", prod[0].rhs);
    for (int i = 1; i < n; i++) {
        printf("%c -> %s\n", prod[i].lhs, prod[i].rhs);
    }

    // initial state
    states = 1;
    item_count[0] = 0;

    char start[20];
    sprintf(start, "%c->.%s", prod[0].lhs, prod[0].rhs);
    add_item(0, start);

    closure(0);

    // build states + transitions
    for (int i = 0; i < states; i++) {

        char done[20];
        int done_count = 0;

        for (int j = 0; j < item_count[i]; j++) {

            char *dot = strchr(items[i][j], '.');

            if (dot && *(dot + 1)) {

                char symbol = *(dot + 1);

                // ✅ skip if already processed
                int skip = 0;
                for (int d = 0; d < done_count; d++) {
                    if (done[d] == symbol) {
                        skip = 1;
                        break;
                    }
                }

                if (skip) continue;

                done[done_count++] = symbol;

                int new_state = goto_state(i, symbol);

                if (new_state != -1) {

                    int found = -1;

                    for (int k = 0; k < states; k++) {
                        if (same_state(k, new_state)) {
                            found = k;
                            break;
                        }
                    }

                    if (found == -1) {
                        found = states;
                        states++;
                    } else {
                        item_count[new_state] = 0;
                    }

                    trans_from[trans_count] = i;
                    trans_to[trans_count] = found;
                    trans_symbol[trans_count] = symbol;
                    trans_count++;
                }
            }
        }
    }

    // printing
    int printed[50] = {0};

    printf("\n3. LR(0) Items\n");

    for (int i = 0; i < states; i++) {

        if (!printed[i]) {

            printf("\nI%d:\n", i);

            for (int j = 0; j < item_count[i]; j++) {
                printf("%s\n", items[i][j]);
            }

            printed[i] = 1;
        }

        for (int t = 0; t < trans_count; t++) {
            if (trans_from[t] == i) {

                printf("\nGoto (I%d, %c)\n", i, trans_symbol[t]);

                if (!printed[trans_to[t]]) {

                    printf("I%d:\n", trans_to[t]);

                    for (int j = 0; j < item_count[trans_to[t]]; j++) {
                        printf("%s\n", items[trans_to[t]][j]);
                    }

                    printed[trans_to[t]] = 1;
                } else {
                    printf("I%d (already shown)\n", trans_to[t]);
                }
            }
        }
    }

    return 0;
}
