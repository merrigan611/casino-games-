//
//  casino games.hpp
//  betting games
//
//  Created by Jack Francis Merrigan on 12/4/26.
//

#ifndef casino_games_hpp
#define casino_games_hpp


#include <stdio.h>
#include <vector>
#include <cmath>
#include <string>
#include <iostream>
#include <limits>
#include <algorithm>
#include <random>
#include <map>
#include <utility>
#include <iomanip>
#include <sstream>
#include <fstream>


class casinoGames{
    
public:
    casinoGames();
    
    std::string pickGame();
    
    void addMoney();
    char cashOut();
    double getMoney();
    
protected:
   static double money;
    
private:
    std::vector<std::string> gameList{"Black Jack", "Poker", "Roulette", "Craps"};

};


class blackJack : public casinoGames{
        
 
public:
        
    blackJack();
    void playBlackJack();
  
private:
    void deal();
    void hit();
    std::string checkCards();
    void printTotal();
    void totalFormula();
    void dealer();
    void clear();
    
      
    double bet;
    std::vector<int> cards;
    std::vector<int> dealersCards;
    int total = 0;
    int dealerTotal =0;
    
    
        
};



class roulette : public casinoGames{
  
public:
    roulette();
    void playRoulette();

private:
   
    void bet(int a);
    int spin();
    void printResult();
    
    double pot;
};
    
class craps : public casinoGames{
    
public:
    craps();
    void playCraps();

private:
    enum betType{
        PASS_LINE, DONT_PASS, COME, DONT_COME, ODDS, FIELD, PLACE, ANY_CRAPS, ANY_SEVEN};
    
    betType createBet();
    int rollDice();
    void result(betType a);
    
    betType side = PASS_LINE;;
    double bet = 0;
    int dieOne = 0;
    int dieTwo = 0;
    int point = 0;
};






struct card{
    int rank;           // 1-13
    int suit;           // 0-3
    int getsuit() const{return suit;}
    int getCardNumber() const{return rank;}
};

class player{
    
public:
    player(std::string n);
    
    void reset();
    std::string getName() const;
    const std::vector<card>& getHand() const;
    
   

    

    std::vector<card> hand;
    double bet = 0;
    bool folded = false;
    std::string name;
};



class poker : public casinoGames{
    
    enum handRank{
        HIGH_CARD, PAIR, TWO_PAIR, THREE_KIND, STRAIGHT,
        FLUSH, FULL_HOUSE, FOUR_KIND, STRAIGHT_FLUSH
    };
    
public:
    poker();
    void playPoker();
    
private:
    // setup
    void buildDeck();
    card drawCard();
    void resetRound();
    void createOps(int a);
    
    
    // dealing
    void hole();
    void flop();
    void turn();
    void river();
    
    // betting
    void playerAction(player& p);
    void botAction(player& p);
    int activePlayers();
    
    // evaluation
    int evaluateHand(std::vector<card> cards);
    std::string stageFile();
    std::string stageKey(const player& p);
    double lookupOdds(std::string file, std::string key);
    double oddsFor(const player& p);
    void showOddsFile(std::string file);
    std::string holeKey(const std::vector<card>& h);
    int score(std::vector<card> c);
    
    
    // showdown
    void determineWinner();
    
    // display
    std::string cardName(card c);
    void printHand(player p);
    void printEnding(player q);
        
    std::vector<player> bots;
    std::vector<card> deck;
    std::vector<card> table;
    double foldBelow = 0.40;
    double ante = 0;
    double pot = 0;
    player main;
    std::string round = "hole";
        
};


#endif
