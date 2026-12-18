#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <algorithm>
#include <fstream>
using namespace std;
char max(char arr[], int len) {
    char max=0;
    for (int i=0;i<len;i++) {
        if (arr[i]>max) max=arr[i];
    }
    return max;
}
long max(long arr[], int len) {
    long max=arr[0];
    for (int i=0;i<len;i++) {
        if (arr[i]>max) max=arr[i];
    }
    return max;
}
int constrain(int param, int min, int max) {
    if (param<min) return min;
    if (param>max) return max;
    return param;
}
struct card {
    char value;
    char suit; // S,C,H,D -> 1,2,3,4;
    bool in_deck;
};
char eval(card cards[5]) {
    char strength=0;
    char values[5];
    for (int i=0;i<5;i++) {
        values[i]=cards[i].value;
    }
    sort(values, values+5, greater<char>());
    char high_card=values[0]-1;
    char status=0; //bit 0 for color, bit 1 for sequence
    if (cards[0].suit==cards[1].suit && cards[1].suit==cards[2].suit && cards[2].suit==cards[3].suit && cards[3].suit==cards[4].suit && values[4]!=0) {
        status|=1;
    }
    if (values[0]-1==values[1] && values[1]-1==values[2] && values[2]-1==values[3] && values[3]-1==values[4]) {
        status|=2;
    }
    char count[15]={0};
    for (int i=0;i<5;i++) {
        count[values[i]]++;
    }
    if (max(count,15)==2) {
        for (int i=2;i<15;i++) {
            if (count[i]==2) {count[i]=0; break;}
        }
        if (max(count,15)==2) strength=2;
        else strength=1;
    }
    if (max(count,15)==3) {
        for (int i=2;i<15;i++) {
            if (count[i]==3) {count[i]=0; break;}
        }
        if (max(count,15)==2) strength=6;
        else strength=3;
    }
    if (status==2) strength=4;
    if (status==1) strength=5;
    if (max(count,15)==4) strength=7;
    if (status==3) strength=8;
    return strength*14+high_card;
}
char best(card cards[7]) {
    char best=0;
    card group[5];
    for (int i=0;i<7;i++) {
        for (int j=i+1;j<7;j++) {
            int counter=0;
            for (int k=0;k<7;k++) {
                if (k==i or k==j) {}
                else {group[counter]=cards[k]; counter++;}
            }
            char evaluation=eval(group);
            if (evaluation>best) best=evaluation;
        }
    }
    return best;
}
class player {
    public:
    card cards[2];
    card table_cards[5]={0};
    char hand_strength;
    signed char weight[291];
    short chips=10000;
    player() {
        for (int i=0;i<sizeof(weight);i++) {
            weight[i]=(rand()%256)-128;
        }
    }
    player(player &p) {
        for (int i=0;i<sizeof(weight);i++) {
            weight[i]=constrain(p.weight[i]+(rand()%21)-10,-128,127);
        }
    }
    void table(card t[], int len) {
        for (int i=0;i<len;i++) {
            table_cards[i]=t[i];
        }
    }
    char choose(char opp_choice, short pot, short call_cost, short opp_chips, char revealed) {
        card total_cards[]={cards[0],cards[1],table_cards[0],table_cards[1],table_cards[2],table_cards[3],table_cards[4]};
        hand_strength=best(total_cards);
        char in[7]={hand_strength, opp_choice, pot/200, call_cost/200, opp_chips/200, revealed, chips/200};
        char h1[16];
        char h2[8];
        long out[3]; //0=fold, 1=call, 2=raise
        int w=0;
        for (int o=0;o<16;o++) {
            long long sum=0;
            for (int i=0;i<7;i++) {
                sum+=in[i]*weight[w];
                w++;
            }
            sum+=weight[w]*127;
            w++;
            h1[o]=constrain(sum>>7,0,127);
        }
        for (int o=0;o<8;o++) {
            long long sum=0;
            for (int i=0;i<16;i++) {
                sum+=h1[i]*weight[w];
                w++;
            }
            sum+=weight[w]*127;
            w++;
            h2[o]=constrain(sum>>7,0,127);
        }
        for (int o=0;o<3;o++) {
            long long sum=0;
            for (int i=0;i<8;i++) {
                sum+=h2[i]*weight[w];
                w++;
            }
            sum+=weight[w]*127;
            w++;
            out[o]=sum;
        }
        char decision=0;
        for (int i=0;i<3;i++) {
            if (out[i]==max(out, 3)) decision=i;
        }
        return decision;
    }
};
class game {
    public:
    player p1;
    player p2;
    short pot;
    card table_cards[5];
    char revealed;
    short call_cost;
    card deck[52];
    game(player& player1, player& player2) {
        p1=player1; p2=player2;
    }
    void reset() {
        p1.chips-=100;
        p2.chips-=100;
        call_cost=1000;
        pot=200;
        revealed=3;
        memset(p1.table_cards,0,15);
        memset(p2.table_cards,0,15);
        for (int i=0;i<4;i++) {
            for (int j=0;j<13;j++) {
                deck[i*13+j].value=j+2;
                deck[i*13+j].suit=i;
                deck[i*13+j].in_deck=1;
            }
        }
    }
    void deal() {
        reset();
        for (int i=0;i<2;i++) {
            int number1;
            int number2;
            number1=rand()%52;
            number2=rand()%52;
            while (!deck[number1].in_deck || !deck[number2].in_deck || number1==number2) {
                number1=rand()%52;
                number2=rand()%52;
            }
            p1.cards[i]=deck[number1];
            p2.cards[i]=deck[number2];
            deck[number1].in_deck=false;
            deck[number2].in_deck=false;
        }
        for (int i=0;i<5;i++) {
            int number;
            number=rand()%52;
            while (!deck[number].in_deck) {
                number=rand()%52;
            }
            table_cards[i]=deck[number];
            deck[number].in_deck=false;
        }
    }
    bool play() {
        p1.chips=10000;
        p2.chips=10000;
        int hands=0;
        deal(); //end of setup
        char last_choice=0;
        while(p1.chips>=100 && p2.chips>=100 && hands<100) {
            if (revealed>5) {
                if (p1.hand_strength>p2.hand_strength) {
                    p1.chips+=pot;
                    last_choice=0;
                    deal();
                    hands++;
                } else if (p2.hand_strength>p1.hand_strength) {
                    p2.chips+=pot;
                    last_choice=0;
                    deal();
                    hands++;
                } else {
                    p1.chips+=pot/2;
                    p2.chips+=pot/2;
                    last_choice=0;
                    deal();
                    hands++;
                }
                continue;
            }
            card usable_table[revealed];
            for (int i=0;i<revealed;i++) {
                usable_table[i]=table_cards[i];
            }
            p1.table(usable_table, revealed);
            p2.table(usable_table, revealed);
            last_choice=p1.choose(last_choice*40, pot, call_cost, p2.chips, (revealed-3)*40);
            if (last_choice==0) {
                p2.chips+=pot;
                last_choice=0;
                deal();
                hands++;
                continue;
            }
            if (last_choice==1) {
                if (p1.chips>call_cost) {
                    p1.chips-=call_cost;
                    pot+=call_cost;
                    call_cost=0;
                } else {
                    p2.chips+=pot;
                    last_choice=0;
                    deal();
                    hands++;
                    continue;
                }
            }
            if (last_choice==2) {
                if (p1.chips>1000) {
                    call_cost=1000;
                    p1.chips-=call_cost;
                    pot+=call_cost;
                } else {
                    call_cost=p1.chips;
                    pot+=p1.chips;
                    p1.chips=0;
                }
            }
            last_choice=p2.choose(last_choice*40, pot, call_cost, p1.chips, (revealed-3)*40);
            if (last_choice==0) {
                p1.chips+=pot;
                last_choice=0;
                deal();
                hands++;
                continue;
            }
            if (last_choice==1) {
                if (p2.chips>call_cost) {
                    p2.chips-=call_cost;
                    pot+=call_cost;
                    call_cost=0;
                } else {
                    p1.chips+=pot;
                    last_choice=0;
                    deal();
                    hands++;
                    continue;
                }
            }
            if (last_choice==2) {
                if (p2.chips>1000) {
                    call_cost=1000;
                    p2.chips-=call_cost;
                    pot+=call_cost;
                } else {
                    call_cost=p2.chips;
                    pot+=p2.chips;
                    p2.chips=0;
                }
            }
            revealed++;
        }
        return p1.chips>p2.chips;
    }
};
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
}