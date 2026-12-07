//
//  main.cpp
//  betting games
//
//  Created by Jack Francis Merrigan on 12/4/26.
//

#include "casino games.hpp"

int main() {
    casinoGames game = casinoGames();
    game.addMoney();
    std::string choice;
    
    do{
        std::string error = "\n Error!";
   
            
            choice = game.pickGame();
            
            
            if(choice == "Black Jack"){
                
                blackJack a = blackJack();
                a.playBlackJack();
               
            }
            
            else if(choice == "Poker"){
                
                poker b = poker();
                b.playPoker();
            }
            else if(choice=="Roulette"){
                roulette c = roulette();
                c.playRoulette();
                
            }
            else if(choice=="Craps"){
                craps d = craps();
                d.playCraps();
            }
            else{
                std::cout<<error;
            }
        
        if(game.getMoney() <= 0){
            
            std::cout<<"\n You're out of chips.";
            break;
        }
    }while( game.cashOut() == 'y');
}

