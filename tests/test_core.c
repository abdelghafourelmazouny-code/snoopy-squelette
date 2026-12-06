/* test_core.c : tests simples lances avec "make test" */
#include "types.h"

#include <assert.h>
#include <stdio.h>

/* TODO: ajouter les tests de chaque module */

int main(void)
{
    assert(NB_LIGNES == 10 && NB_COLONNES == 20);
    (void)puts("Tests : OK");
    return 0;
}
