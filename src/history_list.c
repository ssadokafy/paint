// 履歴の管理: 線形リストによる実装
// TODO と書かれた関数を実装してください
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "history.h"

// 線形リストの要素: コマンド1つ分
typedef struct command Command;
struct command {
    char str[COMMAND_LEN];  // コマンドの文字列
    Command *next;          // 次 (1つ新しい) のコマンド
};

struct history {
    Command *begin;  // 最も古いコマンド (履歴が空なら NULL)
    //結局、history構造体は最初のコマンドのアドレスを持っているだけ
};

History *init_history(void) {
    History *his = malloc(sizeof(History));
    if (his == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    his->begin = NULL;
    return his;
}

void free_history(History *his) {
    // TODO: すべての要素を解放してから、his を解放する
    Command *p = his->begin; //
    while (p != NULL){
        Command *next = p->next; //次の要素を抑える
        free(p);
        p = next;
    }
    free(his);
}

int push_history(History *his, const char *command) { //*commandに入力されたコマンドが入っている
    // TODO: 要素を確保して、リストの末尾に追加する
    Command *q = malloc(sizeof(Command));
    if (q == NULL){
        return 0; //メモリ確保失敗
    }
    strncpy(q->str, command, COMMAND_LEN - 1);
    q->str[COMMAND_LEN - 1] = '\0'; //コマンドの末尾にヌル文字
    q->next = NULL; //その後はNULL（末尾への追加のため）

    if (his->begin == NULL){
        his->begin = q;
        return 1;
    }

    Command *p = his->begin;
    while (p->next != NULL){
        p = p->next; //pを末尾に持っていく
    }
    p->next = q; //リストの末尾に実際に追加
    return 1;

}

void pop_history(History *his) {
    // TODO: リストの末尾の要素を削除する
    if (his->begin == NULL){ //リストが空なら
        return;
    }
    if (his->begin->next == NULL){ //リストにひとつしかなければ
        free(his->begin);
        his->begin = NULL;
        return;
    }

    Command *p = his->begin;
    while (p->next->next != NULL){
        p = p->next; //末尾のひとつ前まで移動
    }
    free(p->next); //末尾を解放
    p->next = NULL;

}

size_t count_history(const History *his) {
    // TODO: リストをたどって、要素の数を数える
    size_t n = 0;
    for (const Command *p = his->begin; p != NULL; p = p -> next){
        n++;
    }
    return n;
}

const char *get_history(const History *his, size_t i) {
    // TODO: 先頭から i 回進んだ要素の文字列を返す
    const Command *p = his->begin;
    while (p != NULL && i > 0){
        p = p->next; //i番目の要素に移動
        i--;
    }
    if (p == NULL){
        return NULL;
    }
    return p->str;
}
