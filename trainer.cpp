#include "poker.h" //custom header file
int main() {
    srand(time(nullptr)); //send for rng
    player match[1024]; //first round of matches
    player match1[512];
    player match2[256];
    player match3[128];
    player match4[64];
    player match5[32];
    player match6[16];
    player match7[8];
    player match8[4];
    player match9[2]; //final match
    player winner; //winner
    player* Pwinner=&winner; //point for 1st place position
    player* round[11]={match,match1,match2,match3,match4,match5,match6,match7,match8,match9,Pwinner}; //array of tournaments
    for (int i=0;i<1024;i++) { //start with random players
        match[i]=player();
    }
    for (int g=0;g<5000;g++) { //5000 generations
        for (int i=0;i<10;i++) { //10 tournaments
            #pragma omp parallel for schedule(dynamic) //run tournaments in parallel
            for (int j=0;j<1024>>i;j+=2) { //run matches for how big they are (1024>>i) and for 2 people per game (j+=2)
                game current_game(round[i][j], round[i][j+1]); //create game with 2 players
                if (current_game.play()) { //if p1 wins
                    round[i+1][j/2]=round[i][j]; //send him to the next round
                } else { //if p2 wins
                    round[i+1][j/2]=round[i][j+1]; //send him to the next round instead
                }
            }
        }
        #pragma omp parallel for schedule(dynamic) //run in parallel
        for (int i=0;i<1024;i++) {
            match[i]=player(winner); //refill first round with mutations of the best player for last generation
        }
        cout << g << "\n"; //output generation number for progress tracking
    }
    ofstream outf("winner.txt"); //open file (creates new file if you dont have a winner.txt in the directory)
    for (int i=0;i<sizeof(winner.weight);i++) {
        outf << (int)winner.weight[i] << ", "; //write the best players weights to the file
    }
    outf.close(); //close file
    return 0;
}