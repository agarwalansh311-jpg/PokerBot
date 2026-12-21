#ifndef POKER_H
#define POKER_H //define header file
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <algorithm>
#include <fstream>
#include <windows.h> //c++ headers required for the codes
using namespace std;
char max(char arr[], int len) { //find the maximum in a character array
    char max=0;
    for (int i=0;i<len;i++) { //scan array for value higher than current max
        if (arr[i]>max) max=arr[i];
    }
    return max;
}
long max(long arr[], int len) { //find maximum for a long array
    long max=arr[0];
    for (int i=0;i<len;i++) {
        if (arr[i]>max) max=arr[i];
    }
    return max;
}
int constrain(int param, int min, int max) { //function for constraining a value to a fixed range
    if (param<min) return min;
    if (param>max) return max;
    return param;
}
struct card { //structure data type for a card
    char value;
    char suit; // S,C,H,D -> 1,2,3,4;
    bool in_deck;
};
char eval(card cards[5]) { //evaluate a set of 5 cards
    char strength=0; //how strong the card is
    char values[5];
    for (int i=0;i<5;i++) {
        values[i]=cards[i].value; //copy only the vlues of the input into a separate array
    }
    sort(values, values+5, greater<char>()); //sort array of values
    char high_card=values[0]-1; //highest card (example:differentiates between a pair of Kings vs a pair of 2s)
    char status=0; //bit 0 for color, bit 1 for sequence
    if (cards[0].suit==cards[1].suit && cards[1].suit==cards[2].suit && cards[2].suit==cards[3].suit && cards[3].suit==cards[4].suit && values[4]!=0) { //if all cards are the same suit
        status|=1; //mark for flush
    }
    if (values[0]-1==values[1] && values[1]-1==values[2] && values[2]-1==values[3] && values[3]-1==values[4]) { //if values are beside each other
        status|=2; //mark for straight
    }
    char count[15]={0}; //count for repeats of card values
    for (int i=0;i<5;i++) {
        count[values[i]]++;
    }
    if (max(count,15)==2) { //pair
        for (int i=2;i<15;i++) {
            if (count[i]==2) {count[i]=0; break;} //remove the pair
        }
        if (max(count,15)==2) strength=2; //two pair
        else strength=1;
    }
    if (max(count,15)==3) { //trio
        for (int i=2;i<15;i++) {
            if (count[i]==3) {count[i]=0; break;} //remove the trio
        }
        if (max(count,15)==2) strength=6; //full house
        else strength=3;
    }
    if (status==2) strength=4; //straight
    if (status==1) strength=5; //flush
    if (max(count,15)==4) strength=7; //4 of a kind
    if (status==3) strength=8; //straight flush
    return strength*14+high_card; //send back strength and highest value in one character
}
char best(card cards[7]) { //find the best possible strength
    char best=0;
    card group[5]; //sample group of cards
    for (int i=0;i<7;i++) { //first card to skip
        for (int j=i+1;j<7;j++) { //second card to skip
            int counter=0;
            for (int k=0;k<7;k++) {
                if (k==i or k==j) {} //skip if the card is one to be skipped
                else {group[counter]=cards[k]; counter++;} //else add the sample
            }
            char evaluation=eval(group); //evaluate sample
            if (evaluation>best) best=evaluation; //if its better than the current best sample, its the new best strength
        }
    }
    return best;
}
class player { //class for players
    public:
    card cards[2]; //hand
    card table_cards[5]={0}; //table cards
    char hand_strength; //how strong the hand is
    signed char weight[291]; //player's brain
    short chips=10000; //how much they have
    player() { //default constructor with random weights
        for (int i=0;i<sizeof(weight);i++) {
            weight[i]=(rand()%256)-128;
        }
    }
    player(player &p) { //constructor that mutates an existing person
        for (int i=0;i<sizeof(weight);i++) {
            weight[i]=constrain(p.weight[i]+(rand()%21)-10,-128,127);
        }
    }
    void table(card t[], int len) { //move cards to table_cards
        for (int i=0;i<len;i++) {
            table_cards[i]=t[i];
        }
    }
    char choose(char opp_choice, short pot, short call_cost, short opp_chips, char revealed) { //function for deciding next step
        card total_cards[]={cards[0],cards[1],table_cards[0],table_cards[1],table_cards[2],table_cards[3],table_cards[4]};
        hand_strength=best(total_cards);
        char in[7]={hand_strength, opp_choice, pot/200, call_cost/200, opp_chips/200, revealed, chips/200}; //input layer, 7 neurons
        char h1[16]; //first hidden layer
        char h2[8]; //second hidden layer
        long out[3]; //0=fold, 1=call, 2=raise //output layer
        int w=0;
        for (int o=0;o<16;o++) { //multiply inputs with weights for first hidden layer
            long long sum=0;
            for (int i=0;i<7;i++) {
                sum+=in[i]*weight[w];
                w++;
            }
            sum+=weight[w]*127; //add biases
            w++;
            h1[o]=constrain(sum>>7,0,127);
        }
        for (int o=0;o<8;o++) { //repeat for second hidden layer
            long long sum=0;
            for (int i=0;i<16;i++) {
                sum+=h1[i]*weight[w];
                w++;
            }
            sum+=weight[w]*127;
            w++;
            h2[o]=constrain(sum>>7,0,127);
        }
        for (int o=0;o<3;o++) { //repeat for output layer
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
            if (out[i]==max(out, 3)) decision=i; //find bot's preferred decision
        }
        return decision;
    }
};
class game { //class for 2 players to play
    public:
    player p1; //players
    player p2;
    short pot; 
    card table_cards[5]; //cards for both
    char revealed; //how many cards are visible
    short call_cost; //how much to call
    card deck[52]; //every card
    game(player& player1, player& player2) { //create game of two players
        p1=player1; p2=player2;
    }
    void reset() { //reset table
        p1.chips-=100;
        p2.chips-=100;
        call_cost=0;
        pot=200;
        revealed=3; //default values
        memset(p1.table_cards,0,15);
        memset(p2.table_cards,0,15); //delete previous memory of common cards
        for (int i=0;i<4;i++) { //clean deck
            for (int j=0;j<13;j++) {
                deck[i*13+j].value=j+2;
                deck[i*13+j].suit=i;
                deck[i*13+j].in_deck=1;
            }
        }
    }
    void deal() {
        reset(); //reset everything
        for (int i=0;i<2;i++) {
            int number1;
            int number2;
            number1=rand()%52; //pick random cards
            number2=rand()%52;
            while (!deck[number1].in_deck || !deck[number2].in_deck || number1==number2) { //while cards are already taken
                number1=rand()%52; //pick new cards
                number2=rand()%52;
            }
            p1.cards[i]=deck[number1]; //take them
            p2.cards[i]=deck[number2];
            deck[number1].in_deck=false; //mark as taken
            deck[number2].in_deck=false;
        }
        for (int i=0;i<5;i++) { //do same for table cards
            int number;
            number=rand()%52;
            while (!deck[number].in_deck) {
                number=rand()%52;
            }
            table_cards[i]=deck[number];
            deck[number].in_deck=false;
        }
    }
    bool play() { //make players play
        p1.chips=10000; //reset money
        p2.chips=10000;
        int hands=0; //counter to prevent infinite loops
        deal(); //end of setup
        char last_choice=0; //opponents choice
        while(p1.chips>=100 && p2.chips>=100 && hands<100) { //while both players can still play
            if (revealed>5) { //if every card is revealed end the game
                if (p1.hand_strength>p2.hand_strength) { //No1 is stronger
                    p1.chips+=pot; //give him pot
                    last_choice=0;
                    deal();
                    hands++;
                } else if (p2.hand_strength>p1.hand_strength) { //No2 is stronger
                    p2.chips+=pot; //give him pot
                    last_choice=0;
                    deal();
                    hands++;
                } else { //equally strong
                    p1.chips+=pot/2; //split pot
                    p2.chips+=pot/2;
                    last_choice=0;
                    deal();
                    hands++;
                }
                continue;
            }
            card usable_table[revealed];
            for (int i=0;i<revealed;i++) {
                usable_table[i]=table_cards[i]; //only give cards that are revealed
            }
            p1.table(usable_table, revealed); //put it in player's personal memory
            p2.table(usable_table, revealed);
            last_choice=p1.choose(last_choice*40, pot, call_cost, p2.chips, (revealed-3)*40); //player one makes choice
            if (last_choice==0) { //fold
                p2.chips+=pot;
                last_choice=0;
                deal();
                hands++;
                continue;
            }
            if (last_choice==1) { //call
                if (p1.chips>call_cost) {
                    p1.chips-=call_cost;
                    pot+=call_cost;
                    call_cost=0;
                } else { //if not enough money default to fold
                    p2.chips+=pot;
                    last_choice=0;
                    deal();
                    hands++;
                    continue;
                }
            }
            if (last_choice==2) { //raise
                if (p1.chips>1000) {
                    call_cost=1000;
                    p1.chips-=call_cost;
                    pot+=call_cost;
                } else { //if not atleast 1k go all in
                    call_cost=p1.chips;
                    pot+=p1.chips;
                    p1.chips=0;
                }
            }
            last_choice=p2.choose(last_choice*40, pot, call_cost, p1.chips, (revealed-3)*40); //do same for second player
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
        return p1.chips>p2.chips; //return true if No1 won
    }
};
#endif