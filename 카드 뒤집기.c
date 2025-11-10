#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int card[4][4];           
int opened_card[4][4];    

void shuffle() {
  int temp[16];
  for (int i = 0; i < 8; i++) {

    temp[i * 2] = i + 1;
    temp[(i * 2) + 1] = i + 1;

  }
  // 섞기
  for (int i = 15; i > 0; i--) {

    int j = rand() % (i + 1);
    int t = temp[i];
    temp[i] = temp[j];
    temp[j] = t;

  }
  for (int i = 0; i < 16; i++) {

    card[i / 4][i % 4] = temp[i];
    opened_card[i / 4][i % 4] = 0;  // 처음엔 다 0

  }
}

void print_board(int x1, int y1, int x2, int y2) {
  printf("\n카드 맞추기 게임\n");
  printf("   0  1  2  3\n");
  for (int i = 0; i < 4; i++) {

    printf("%d ", i);
    for (int j = 0; j < 4; j++) {

      // 맞춘 카드거나 이번에 뒤집은 카드면 숫자 보여주기
      if (opened_card[i][j] == 1 || (i == x1 && j == y1) || (i == x2 && j == y2)) {
        printf(" %d ", card[i][j]);
      }
      else {
        printf(" * ");
      }
    }
    printf("\n");

  }
}

int allopened() {// 클리어 확인
  for (int i = 0; i < 4; i++) {

    for (int j = 0; j < 4; j++) {

      if (opened_card[i][j] == 0)
        return 0;

    }
  }
  return 1;
}

int main() {
  srand((unsigned)time(NULL));
  shuffle();

  while (1) {
    print_board(-1, -1, -1, -1);  // 존재하지 않는 좌표를 넘겨줌으로 출력기능만 시행

    if (allopened()) {

      printf("게임 클리어!\n");
      break;

    }

    int x1, y1, x2, y2;

    // 첫 번째 카드 선택
    printf("첫 번째 카드 선택 (행 열): ");
    scanf_s("%d %d", &x1, &y1);

    // 두 번째 카드 선택
    printf("두 번째 카드 선택 (행 열): ");
    scanf_s("%d %d", &x2, &y2);

    // 체크
    if ((x1 == x2 && y1 == y2) ||
      x1 < 0 || x1 > 3 || y1 < 0 || y1 > 3 ||
      x2 < 0 || x2 > 3 || y2 < 0 || y2 > 3) {

      printf("잘못된 입력입니다. 다시 골라주세요.\n");
      continue;

    }

    // 이미 맞춘 카드 선택
    if (opened_card[x1][y1] == 1 || opened_card[x2][y2] == 1) {

      printf("이미 맞춘 카드입니다. 다시 골라주세요.\n");
      continue;

    }

    // 이번 턴에 뒤집은 카드 보여주기
    print_board(x1, y1, x2, y2);

    // 숫자 비교
    if (card[x1][y1] == card[x2][y2]) {

      printf("짝 맞추기 성공!\n");
      opened_card[x1][y1] = 1;  // 맞춘 카드 공개 유지
      opened_card[x2][y2] = 1;

    }
    else {

      printf("짝이 아니에요. 다시 시도하세요.\n");

    }
  }

  return 0;
}
