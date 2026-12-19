#include "poker.h"
int main() {
    srand(time(nullptr));
    player match[1024];
    player match1[512];
    player match2[256];
    player match3[128];
    player match4[64];
    player match5[32];
    player match6[16];
    player match7[8];
    player match8[4];
    player match9[2];
    player winner;
    player* Pwinner=&winner;
    player* round[11]={match,match1,match2,match3,match4,match5,match6,match7,match8,match9,Pwinner};
    for (int i=0;i<1024;i++) {
        match[i]=player();
    }
    for (int g=0;g<5000;g++) {
        for (int i=0;i<10;i++) {
            #pragma omp parallel for schedule(dynamic)
            for (int j=0;j<1024>>i;j+=2) {
                game current_game(round[i][j], round[i][j+1]);
                if (current_game.play()) {
                    round[i+1][j/2]=round[i][j];
                } else {
                    round[i+1][j/2]=round[i][j+1];
                }
            }
        }
        #pragma omp parallel for schedule(dynamic)
        for (int i=0;i<1024;i++) {
            match[i]=player(winner);
        }
        cout << g << "\n";
    }
    ofstream outf("winner.txt");
    for (int i=0;i<sizeof(winner.weight);i++) {
        outf << (int)winner.weight[i] << ", ";
    }
    outf.close();
    return 0;
}