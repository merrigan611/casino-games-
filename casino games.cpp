//
//  casino games.cpp
//  betting games
//
//  Created by Jack Francis Merrigan on 12/4/26.
//

#include "casino games.hpp"

casinoGames::casinoGames(){
    double a;
    std::cout<<"\n How much money do you want in chips";
    std::cin>>a;
    
    money +=a;
}

std::string casinoGames::pickGame(){
    bool correct = false;
    std::string a;
    
    do{
        
        std::cout<<"\n What game do you want to play (case sentive, type in the case and format of the game as it appears on the screen): \n Black Jack /n Poker /n Roulette /n Craps \n Slots";
        std::cin>>a;
        
        for(int i =0; i< gameList.size(); i++){
            if(gameList[i] == a){
                correct = true;
                return a;
            }
        }
    }while(correct == false);
    
    return "error";
}

void casinoGames::addMoney(){
    double amount;
    
    std::cout<<"\n How much do you want to add: ";
    std::cin>>amount;
    
    money += amount;
}

char casinoGames::cashOut(){
    char response;
    
    std::cout<<"\n do you want to play another game(y/n): ";
    std::cin>>response;
    
    if(response == 'n'){
        std::cout<<"\n You have left the casino with $"<<money<<"!";
    }
    
    
    return response;
}
double casinoGames::getMoney(){
    return money;
}

//____________________________________________________________________________

blackJack::blackJack(){
    std::cout<<"\n |||Welcome to the game of Black Jack!|||";
}


void blackJack::playBlackJack(){
    char response = 'w';
    
    
    
    do{
        std::cout<<"\n How much do you want to bet: $";
        if(!(std::cin>>bet)){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            bet = 0;
        }
    }while(bet <= 0 || bet > money);
    deal();
    printTotal();
        
    std::string choice;
    do{
        do{
            
            std::cout<<"\n hit or stand?";
            std::cin>>choice;
           
            if(choice == "Hit" || choice == "hit"){
                hit();
                totalFormula();
                printTotal();
                if(checkCards() == "done"){
                    choice = "stand";
                }
            }
            else{
                choice = "stand";
            }
            

        }while(choice == "Hit" || choice == "hit");
        
        if(total<22){
            dealer();
        }
        
        std::cout<<"\n Money: "<<money;
    if(money <= 0){
        std::cout<<"\n You're out of money.";
        break;
    }
    
        std::cout<<"\n Play again? (y/n): ";
        std::cin>>response;
    }while(response == 'y'|| 'Y');
}


void blackJack::deal(){
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> cardDist(1, 13);
    
    clear();
    
    int cardOne = cardDist(rng);
    int cardTwo = cardDist(rng);
   
    cards.push_back(cardOne);
    cards.push_back(cardTwo);
    
    totalFormula();
    
}

void blackJack::hit(){
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> cardDist(1, 13);
    
    int cardAdded = cardDist(rng);
   
    cards.push_back(cardAdded);
   
    
}

std::string blackJack::checkCards(){
    if(total>21){
        std::cout<<"\nbust";
        money-=bet;
        return "done";
    }
    else{
        return "hit";
    }
    
    return "hit";
}

void blackJack::printTotal(){
    std::cout<<"\n Your total is: "<<total;
}

void blackJack::totalFormula(){
    total = 0;
    int aceCheck = 0;
    
    for(int i = 0; i< cards.size(); i++){
        if(cards[i] >= 10){
            aceCheck += 10;
        }
        else if(cards[i]==1){
            aceCheck+=11;
        }
        else{
            aceCheck += cards[i];
        }
    }
        
        for(int i = 0; i< cards.size(); i++){
            if(cards[i]>=10){
                total+=10;
            }
            else if(cards[i] == 1){
                if(aceCheck > 21){
                    total += 1;
                    aceCheck -=10;
                }
                else{
                    total +=11;
                }
            }
            else{
                total += cards[i];
            }
        }
    }


void blackJack::clear(){
    
    cards.clear();
    
}


void blackJack::dealer(){
    
    dealersCards.clear();
    
    //deals to dealer
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> cardDist(1, 13);
    
    //adds to dealers hand
    int cardOne = cardDist(rng);
    int cardTwo = cardDist(rng);
    
    dealersCards.push_back(cardOne);
    dealersCards.push_back(cardTwo);
    
    //checks status of hand, hits until 17 or more
    while(true){
        dealerTotal = 0;
        int dealerAceCheck = 0;
        
        for(int i = 0; i< dealersCards.size(); i++){
            if(dealersCards[i]>=10){
                dealerAceCheck += 10;
            }
            else if(dealersCards[i]==1){
                dealerAceCheck += 11;
            }
            else{
                dealerAceCheck += dealersCards[i];
            }
        }
        
        for(int i = 0; i< dealersCards.size(); i++){
            if(dealersCards[i]>=10){
                dealerTotal+=10;
            }
            else if(dealersCards[i] == 1){
                if(dealerAceCheck > 21){
                    dealerTotal += 1;
                    dealerAceCheck -= 10;
                }
                else{
                    dealerTotal += 11;
                }
            }
            else{
                dealerTotal += dealersCards[i];
            }
        }
        
        if(dealerTotal >= 17) break;
        dealersCards.push_back(cardDist(rng));
    }
    
    std::cout<<"\n Dealer total: "<<dealerTotal;
    
    if(dealerTotal > 21 || total > dealerTotal){
        std::cout<<"\n You win!";
        money += bet;
    }
    else if(total == dealerTotal){
        std::cout<<"\n Push.";
    }
    else{
        std::cout<<"\n Dealer wins.";
        money -= bet;
    }
}
    

//_____________________________________________________________________

roulette::roulette(){
    std::cout<<"\n||| Welcome to the game of Roulette!|||";
}

void roulette::playRoulette(){
    char response = 'w';
    do{
 
        bet(spin());
        printResult();
        
        if(money <= 0){
            std::cout<<"\n You're out of money.";
            break;
        }
        
        std::cout<<"\n Do you wish to continue playing this game(n/y): ";
        std::cin>>response;
        
    }while(response == 'y' || response == 'Y');
    
}
int roulette::spin(){
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> wheel(0, 36);
    
    int land = wheel(rng);
    
    return land;
}

void roulette::bet(int a){
    std::string betMadePosition;
    int number = 0;
    
    std::cout<<"\n Make a bet(red, black, green/0, or a certain number): ";
    std::cin>>betMadePosition;
    std::cout<<"\n How much do you want to bet: $";
   
    do{
        std::cout<<"\n How much do you want to bet: $";
        if(!(std::cin>>pot)){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            pot = 0;
        }
    }while(pot <= 0 || pot > money);
    
    if(betMadePosition == "red"|| betMadePosition=="black" || betMadePosition == "green"){
        if(betMadePosition == "red" && a%2==1){
            money +=pot;
        }
        else if(betMadePosition == "black"&& a%2==0 && a!=0){
            money +=pot;
        }
        else if(a==0 && betMadePosition=="green"){
            money+=pot*35;
        }
        else{
            money-=pot;
        }
    }
    else{
        number = std::stoi(betMadePosition);//check

        if(number == a){
            money += 35*pot;
        }
        else{
            money-=pot;
        }
    }
    
    
}
//___________________________________________________________________________________________________
craps::craps(){
    std::cout<<"\n||| Welcome to the game of Craps|||";
}
void craps::playCraps(){
   char response = 'w';
    do{
        betType choice = createBet();
        rollDice();
        
        result(choice);
        
        std::cout<<"\n Money: "<<money;
        if(money <= 0){
            std::cout<<"\n You're out of money.";
            break;
        }
        std::cout<<"\n Do you wish to continue playing this game(n/y): ";
        std::cin>>response;
    }while(response == 'y' || response == 'Y');
}


craps::betType craps:: createBet(){
    bool correct = false;
    std::string betMade;
     betType pick = PASS_LINE;
    
    do{
        
        std::cout<<"\n Pick a bet(pass, dontpass, field, anycraps, or anyseven): ";
        std::cin>>betMade;
        std::transform(betMade.begin(), betMade.end(), betMade.begin(), ::tolower);
        
        
        
        if(betMade == "pass"){
            pick = PASS_LINE;
            correct = true;
        }
        else if(betMade == "dontpass"){
            pick = DONT_PASS;
            correct = true;
        }
        else if(betMade == "field"){
            pick = FIELD;
            correct = true;
        }
        else if(betMade == "anycraps" ){
            pick = ANY_CRAPS;
            correct = true;
        }
        else if(betMade == "anyseven"){
            pick = ANY_SEVEN;
            correct = true;
        }
        else{
            std::cout<<"\n Error!";
        }
        
        if(correct == true){
            std::cout<<"\nHow much do you want to bet: $";
            std::cin>>bet;
            
            if(std::cin.fail() || bet <= 0 || bet > money){
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout<<"\n Invalid amount!";
                correct = false;
            }
        }
        
    }while(correct == false);
    
    return pick;
}

int craps::rollDice(){
   
    
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> die(1, 6);
    
    dieOne = die(rng);
    dieTwo = die(rng);
    
    int dice = dieOne + dieTwo;
    
    return dice;
}

void craps::result(betType a){
    int roll = dieOne + dieTwo;
    double payout = 0;
    bool push = false;
    
    std::cout<<"\n You rolled "<<roll;
    
    if(a == PASS_LINE || a == DONT_PASS){
        bool passWins = false;
        bool barTwelve = false;
        
        if(roll == 7 || roll == 11){
            passWins = true;
        }
        else if(roll == 2 || roll == 3 || roll == 12){
            if(roll == 12) barTwelve = true;
        }
        else{
            point = roll;
            std::cout<<"\n Point is "<<point;
            do{
                roll = rollDice();
                std::cout<<"\n You rolled "<<roll;
            }while(roll != point && roll != 7);
            passWins = (roll == point);
        }
        
        if(a == PASS_LINE){
            if(passWins) payout = 1;
        }
        else if(barTwelve){
            push = true;
        }
        else if(!passWins){
            payout = 1;
        }
    }
    else if(a == FIELD){
        if(roll == 2 || roll == 12) payout = 2;
        else if(roll == 3 || roll == 4 || roll == 9 || roll == 10 || roll == 11) payout = 1;
    }
    else if(a == ANY_CRAPS){
        if(roll == 2 || roll == 3 || roll == 12) payout = 7;
    }
    else if(a == ANY_SEVEN){
        if(roll == 7) payout = 4;
    }
    
    if(push){
        std::cout<<"\n Push.";
    }
    else if(payout > 0){
        std::cout<<"\n You win!";
        money += bet*payout;
    }
    else{
        std::cout<<"\n You lose.";
        money -= bet;
    }
}

//____________________________________________________________________


player::player(std::string n){
    name = n;
    
    }

void player::reset(){
    name = "";
    bet = 0;
    hand.clear();
    folded = false;
    
}
const std::vector<card>& player::getHand() const{
       return hand;
}

std::string player::getName() const{
    return name;
}

//_____________________________________________________________________

poker::poker() : main("You"){
    std::cout<<"\n|||| Welcome to the game of Poker!|||";
    
}

void poker::playPoker(){
    std::string person;
    std::cout<<"What is your name: ";
    std::cin>>person;
    
    main = player(person);
    
    int peopleNumber = 0;
    std::cout<<"\nHow many opponents: ";
    std::cin>>peopleNumber;
    if(peopleNumber < 1) peopleNumber = 1;
    if(peopleNumber > 10) peopleNumber = 10;
    
    createOps(peopleNumber);
   
    do{
        std::cout<<"\n How much do you want to ante: $";
        if(!(std::cin>>ante)){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            ante = 0;
        }
    }while(ante <= 0 || ante > money);
    
    resetRound();
    buildDeck();
    
    
    hole();
    if(activePlayers() <= 1){ determineWinner(); return; }
 
    
    flop();
    if(activePlayers() <= 1){ determineWinner(); return; }
   
    
    turn();
    if(activePlayers() <= 1){ determineWinner(); return; }
    
    
    river();
    if(activePlayers() <= 1){ determineWinner(); return; }
   
    
    determineWinner();
    
    
}

// setup
void poker::buildDeck(){
    deck.clear();
    for(int s = 0; s < 4; s++){
        for(int r = 1; r <= 13; r++){
            deck.push_back({r, s});
        }
    }
    static std::mt19937 rng(std::random_device{}());
       std::shuffle(deck.begin(), deck.end(), rng);
}
card poker::drawCard(){
    card c = deck.back();
    deck.pop_back();
    return c;

}
void poker::resetRound(){
    
    table.clear();
    pot = 0;
    main.reset();
    for(int i = 0; i < bots.size(); i++){
        bots[i].reset();
    }
    
}
void poker::createOps(int a){
    bots.clear();
    for(int i = 0; i <a; i++){
        bots.push_back(player("Bot"+std::to_string(i+1)));;
    }
}
// dealing
void poker::hole(){
    for(int e = 0; e < 2; e++){
        main.hand.push_back(drawCard());
        
        for(int i = 0; i < bots.size(); i++){
            bots[i].hand.push_back(drawCard());
        }
    }
    printHand(main);
    
    playerAction(main);
    
    for(int i = 0; i<bots.size(); i++){
        botAction(bots[i]);
    }
    
    
}
void poker::flop(){//burn 1
    drawCard();
    
    for(int i = 0; i < 3; i++) {
        table.push_back(drawCard());
    }
    playerAction(main);
    
    for(int i = 0; i<bots.size(); i++){
        botAction(bots[i]);
        
    }
}
void poker::turn(){
    drawCard();
    table.push_back(drawCard());
    
    playerAction(main);
    
    for(int i = 0; i<bots.size(); i++){
        botAction(bots[i]);
        
    }
}
void poker::river(){
    drawCard();
    table.push_back(drawCard());
    
    playerAction(main);
    
    
    for(int i = 0; i<bots.size(); i++){
        botAction(bots[i]);
        
    }
}

// betting



void poker::playerAction(player& p){
    
    if(p.folded == true) return;
    
    std::string choice;
    std::cout<<"\n Your chance to win: "<<oddsFor(p) * 100<<"%";
    std::cout<<"\n fold or stay? ";
    std::cin>>choice;
    
    if(choice == "fold" || choice == "Fold"){
        p.folded = true;
    }
    
    if(table.size() > 0){
        std::cout<<"\n Table: ";
        for(int i = 0; i < table.size(); i++){
            std::cout<<cardName(table[i])<<" ";
        }
        printHand(p);
    }
    
}
void poker::botAction(player& p){
    
    if(p.folded == true) return;
    
    if(oddsFor(p) < foldBelow){
        p.folded = true;
        std::cout<<"\n "<<p.getName()<<" folds.";
    }
    else{
        std::cout<<"\n "<<p.getName()<<" continues.";
    }
    
}
int poker::activePlayers(){
    int d = 0;
    
    if(main.folded == false) d++;
    for(int i = 0; i < bots.size(); i++){
        if(bots[i].folded == false) d++;
    }
    
    return d;
}




//evaluation
int poker::evaluateHand(std::vector<card> cards){    // 5 to 7 cards
    size_t n = cards.size();
    int best = 0;
    
    for(int mask = 0; mask < (1<<n); mask++){
        std::vector<card> five;
        
        for(int i = 0; i < n; i++){
            if(mask & (1<<i)){
                five.push_back(cards[i]);
            }
        }
        
        if(five.size() == 5){
            int s = score(five);
            if(s > best){
                best = s;
            }
        }
    }
    return best;
}
std::string poker::stageFile(){
    std::string file = "river.txt";
        
        if(table.size() == 0){
            file = "hole.txt";
        }
        else if(table.size() == 3){
            file = "flop.txt";
        }
        else if(table.size() == 4){
            file = "turn.txt";
        }
        
        return file;
    
}
std::string poker:: stageKey(const player& p){
    std::string key;
        
        if(table.size() == 0){
            key = holeKey(p.getHand());
        }
        else{
            std::vector<card> allCards = p.getHand();
            
            for(int i = 0; i < table.size(); i++){
                allCards.push_back(table[i]);
            }
            
            key = std::to_string(evaluateHand(allCards)/759375);
        }
        
        return key;
}
double poker::lookupOdds(std::string file, std::string key){
    std::ifstream in(file);
        std::string line;
        bool found = false;
        double odds = -1;
        
        if(!in){
            std::cout<<"\n Could not open "<<file;
            return odds;
        }
        
        while(found == false && std::getline(in, line)){
            
            size_t comma = line.find(',');
            std::string lineKey = line.substr(0, comma);
            
            if(lineKey == key){
                odds = std::stod(line.substr(comma + 1));
                found = true;
            }
        }
        
        in.close();
        return odds;
}
double poker:: oddsFor(const player& p){
    double odds = lookupOdds(stageFile(), stageKey(p));
      
      if(odds < 0){
          odds = 0.5;
      }
      
      return odds;
}
void poker::showOddsFile(std::string file){
    std::ifstream in(file);
       std::string line;
       
       while(std::getline(in, line)){
           
           size_t comma = line.find(',');
           std::string key = line.substr(0, comma);
           double odds = std::stod(line.substr(comma + 1));
           
           std::cout<<"\n "<<key<<"  "<<odds * 100<<"%";
       }
       
       in.close();
}



int poker::score(std::vector<card> c){
    int r[5];
    bool flush = true;
    
    for(int i = 0; i < 5; i++){
        r[i] = c[i].rank;
        if(r[i] == 1){
            r[i] = 14;
        }
        if(c[i].suit != c[0].suit){
            flush = false;
        }
    }
    std::sort(r, r+5, std::greater<int>());
    
    bool straight = true;
    for(int i = 0; i < 4; i++){
        if(r[i] - r[i+1] != 1){
            straight = false;
        }
    }
    if(r[0]==14 && r[1]==5 && r[2]==4 && r[3]==3 && r[4]==2){   // A-2-3-4-5
        straight = true;
        r[0] = 1;
        std::sort(r, r+5, std::greater<int>());
    }
    
    int cnt[15] = {0};
    for(int i = 0; i < 5; i++){
        cnt[r[i]]++;
    }
    
    std::vector<std::pair<int,int>> groups;          // (count, rank)
    for(int v = 1; v <= 14; v++){
        if(cnt[v] > 0){
            groups.push_back({cnt[v], v});
        }
    }
    std::sort(groups.begin(), groups.end(), std::greater<std::pair<int,int>>());
    
    int category = 0;
    if(straight && flush)                                   category = 8;
    else if(groups[0].first == 4)                           category = 7;
    else if(groups[0].first == 3 && groups[1].first == 2)   category = 6;
    else if(flush)                                          category = 5;
    else if(straight)                                       category = 4;
    else if(groups[0].first == 3)                           category = 3;
    else if(groups[0].first == 2 && groups[1].first == 2)   category = 2;
    else if(groups[0].first == 2)                           category = 1;
    
    int point = category;
    for(int i = 0; i < groups.size(); i++){
        for(int k = 0; k < groups[i].first; k++){
            point = point*15 + groups[i].second;
        }
    }
    return point;
}


std::string poker::holeKey(const std::vector<card>& h){
    std::string names = "23456789TJQKA";
    int a = h[0].rank;
    int b = h[1].rank;
    
    if(a == 1){
        a = 14;
    }
    if(b == 1){
        b = 14;
    }
    bool suited = (h[0].suit == h[1].suit);
    
    if(a < b){
        int temp = a;
        a = b;
        b = temp;
    }
    
    std::string key = "";
    key += names[a-2];
    key += names[b-2];
    
    if(a != b){
        if(suited){
            key += "s";
        }
        else{
            key += "o";
        }
    }
    return key;
}
//card extraction

void poker::determineWinner(){
    int bestScore = -1;
    std::string winner = "nobody";
    bool mainWins = false;
    
    if(main.folded == false){
        std::vector<card> allCards = main.getHand();
        for(int i = 0; i < table.size(); i++){
            allCards.push_back(table[i]);
        }
        bestScore = evaluateHand(allCards);
        winner = main.getName();
        mainWins = true;
    }
    printEnding(main);
    
    for(int j = 0; j < bots.size(); j++){
        printEnding(bots[j]);
        
        if(bots[j].folded == false){
            std::vector<card> allCards = bots[j].getHand();
            for(int i = 0; i < table.size(); i++){
                allCards.push_back(table[i]);
            }
            int points = evaluateHand(allCards);
            
            if(points > bestScore){
                bestScore = points;
                winner = bots[j].getName();
                mainWins = false;
            }
        }
    }
    std::cout<<"\n Winner: "<<winner;
    
    pot = ante * (bots.size() + 1);
    if(mainWins == true){
        money += pot - ante;
        std::cout<<"\n You won $"<<pot - ante<<"!";
    }
    else{
        money -= ante;
        std::cout<<"\n You lost $"<<ante<<".";
    }
}


// display
std::string poker::cardName(card c){
    std::string name;
    std::string suits[4] = {"S", "H", "D", "C"};
    
    if(c.rank == 1){
        name = "A";
    }
    else if(c.rank == 11){
        name = "J";
    }
    else if(c.rank == 12){
        name = "Q";
    }
    else if(c.rank == 13){
        name = "K";
    }
    else{
        name = std::to_string(c.rank);
    }
    
    return name + suits[c.suit];
    
}
void poker::printHand(player p){
    std::cout<<"\n"<<p.getName()<<" has: ";
    for(int i = 0; i < p.hand.size(); i++){
        std::cout<<cardName(p.getHand()[i])<<" ";
    }
}

void poker::printEnding(player q){
    std::cout<<"\n"<<q.getName()<<" had: ";
    for(int i = 0; i < q.hand.size(); i++){
        std::cout<<cardName(q.hand[i])<<" ";
    }
}
