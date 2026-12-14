#include "search.h"

#include <stdlib.h>
#include <stdint.h>

/*
 * TODO 1: KMP DFA хүснэгт байгуулах
 */
void kmp_build_dfa(const unsigned char *pattern, size_t m,
                   size_t *dfa, size_t *restart)
{
    size_t c, j;
    size_t X = 0;

    /* Эхний төлөвийн шилжилтүүд */
    for (c = 0; c < KMP_ALPHABET; c++)
        dfa[c * m] = 0;

    dfa[(size_t)pattern[0] * m] = 1;

    /* Бусад төлөвүүдийг байгуулах */
    for (j = 1; j < m; j++) {

        /* Өмнөх төлөвийн мэдээллийг хуулна */
        for (c = 0; c < KMP_ALPHABET; c++)
            dfa[c * m + j] = dfa[c * m + X];

        /* Тухайн тэмдэгтийн шилжилт */
        dfa[(size_t)pattern[j] * m + j] = j + 1;

        /* Restart төлөвийг шинэчилнэ */
        X = dfa[(size_t)pattern[j] * m + X];
    }

    *restart = X;
}

/*
 * TODO 2: Бүх тааралтыг хайх
 */
int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
{
    size_t *dfa;
    size_t restart;
    size_t state = 0;
    size_t i;
    size_t cells;

    /* Оролтын параметрүүдийг шалгах */
    if (pattern == NULL || m == 0 || emit == NULL)
        return SEARCH_BAD_ARGUMENT;

    if (n > 0 && text == NULL)
        return SEARCH_BAD_ARGUMENT;

    /* Хоосон текст эсвэл хэв текстээс урт */
    if (n < m)
        return SEARCH_OK;

    /* Санах ойн overflow шалгах */
    if (m > SIZE_MAX / KMP_ALPHABET)
        return SEARCH_BAD_ARGUMENT;

    cells = m * KMP_ALPHABET;

    if (cells > SIZE_MAX / sizeof(size_t))
        return SEARCH_BAD_ARGUMENT;

    /* DFA хүснэгтэд санах ой хуваарилах */
    dfa = malloc(cells * sizeof(size_t));

    if (dfa == NULL)
        return SEARCH_NO_MEMORY;

    /* DFA хүснэгт байгуулах */
    kmp_build_dfa(pattern, m, dfa, &restart);

    /* Текстийг нэг удаа унших */
    for (i = 0; i < n; i++) {

        /* Төлөв шилжүүлэх */
        state = dfa[(size_t)text[i] * m + state];

        /* Бүтэн хэв таарсан эсэх */
        if (state == m) {

            size_t position = i + 1 - m;

            /* Таарсан байрлалыг мэдээлэх */
            if (emit(position, context) != 0) {
                free(dfa);
                return SEARCH_OUTPUT_ERROR;
            }

            /* Давхцсан тааралтыг үргэлжлүүлэн хайх */
            state = restart;
        }
    }

    /* Санах ой чөлөөлөх */
    free(dfa);

    return SEARCH_OK;
}