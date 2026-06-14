/*
    Dr. Mark E. Lehr
    CSC 7 Template for Mastermind AI
    May 11th, 2021
    Modified by: Demetri Nicart
    Modified on: 06/14/26
 */

//System Libraries
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <iomanip>
using namespace std;

//Function Prototypes
string AI(char,char);
bool eval(string,string,char &,char &);
string set();

int main(int argc, char** argv) {
    //Set the random number seed
    srand(static_cast<unsigned int>(time(0)));
    
    //Declare variables
    string code,guess;  //code to break, and current guess
    char rr,rw;         //right digit in right place vs. wrong place
    int nGuess;         //number of guesses
    
    //Initialize Values
    nGuess=0;
    code=set();
    rr=rw=0;
    
    //Loop until solved and count to find solution
    do{
       nGuess++;
       guess=AI(rr,rw);
    }while(eval(code,guess,rr,rw));
    
    //Output the solution
    cout<<"Number of guesses using Linear Search = "<<nGuess<<endl;
    cout<<code<<"="<<guess<<endl;

    //Exit the program
    return 0;
}

string AI(char rr,char rw){
    /* MASTERMIND AI ALGORITHM
     * Strategy: Three-phase approach to solve code in maximum 27 guesses
     * Phase 1: Identify which digits (0-9) exist in the code
     * Phase 2: Determine the position of each digit
     * Phase 3: Return the complete solution
     */
    static bool firstCall=true;

    static int phase=1;  //1=Find digits, 2=Find positions
    static int nextDigit=0; //Next digit to try

    static int count[10]={0}; //Count of each digit in code
    static int totalFound=0; //Total digits found so far (Version 2 optimization: early exit when 4 found)

    static int filler = -1; //A known digit used as filler in position testing
    
    static char answer[5]= {'?','?','?','?','\0'}; //Current guess
    static bool placed[4]={false,false,false,false}; //Positions already placed
    static int positionsFound=0; //Number of positions found

    static int currentDigit=0; //Current digit being tested in Phase 2
    static int currentPos=0; //Current position being tested (0-3)
    static int foundForDigit=0; //Number of positions found for current digit (Version 3 optimization)

    static int lastType=0; //0=Initial, 1=Digit Test, 2=Position Test
    static int lastDigit=-1; //Last digit tested
    static int lastPos=-1; //Last position tested

    // Process feedback from previous guess
    if(!firstCall)
    {
        if(lastType == 1)
        {
            // Phase 1 feedback: Count how many times this digit appears in code
            int amount = rr + rw;
            count[lastDigit] = amount;
            totalFound += amount;
        }
        else if(lastType == 2)
        {
            // Phase 2 feedback: If feedback shows right digit in right place, record position
            currentPos = lastPos + 1;
            if(rr>0)
            {
                answer[currentPos] = currentDigit + '0';
                placed[currentPos] = true;
                positionsFound++;
                foundForDigit++;
            }
        }
    }
    else
    {
        firstCall = false;
    }

    // ===== PHASE 1: FIND WHICH DIGITS EXIST IN THE CODE =====
    if(phase == 1)
    {
        // Version 2 Optimization: Stop early if all 4 digits found (don't test 0-9 completely)
        if(totalFound >= 4 || lastDigit >= 9)
        {
            phase = 2;
            for(int d = 0; d < 10; d++)
            {
                if(count[d] > 0)
                {
                    filler = d;
                    break;
                }
            }
            currentDigit = 0;
            currentPos = 0;
            foundForDigit = 0;
        }
        else
        {
            // Test current digit (0-9) in all four positions: "0000", "1111", etc.
            string guess = "0000";
            guess[0] = nextDigit + '0';
            guess[1] = nextDigit + '0';
            guess[2] = nextDigit + '0';
            guess[3] = nextDigit + '0';

            lastType = 1;  // Mark this as a digit-finding guess
            lastDigit = nextDigit;
            lastPos = -1;

            nextDigit++;
            return guess;
        }
    }
    // ===== PHASE 2: FIND POSITION OF EACH DIGIT =====
    if(phase == 2)
    {
        while(true)
        {
            // Once all 4 positions found, move to Phase 3 (return answer)
            if(positionsFound >= 4)
            {
                phase = 3;
                return string(answer);
            }
            // Skip digits that don't exist in the code
            while (currentDigit <= 9 && count[currentDigit] == 0)
            {
                currentDigit++;
                currentPos = 0;
                foundForDigit = 0;
            }
            if(currentDigit > 9)
            {
                phase = 3;
                return string(answer);
            }
            // Version 3 Optimization: Stop testing a digit once all its occurrences are placed
            if(foundForDigit >= count[currentDigit])
            {
                currentDigit++;
                currentPos = 0;
                foundForDigit = 0;
                continue;
            }

            // Count how many unfilled positions remain
            int unknownRemaining = 0;
            for(int i = 0; i < 4; i++)
            {
                if(!placed[i])
                    unknownRemaining++;
            }

            // Version 3 Optimization: If we need more positions than available, auto-fill remaining
            int stillNeed= count[currentDigit] - foundForDigit;
            if(stillNeed > unknownRemaining)
            {
                // Auto-place this digit in all remaining positions (only possibility)
                for(int i = 0; i < 4; i++)
                {
                    if(!placed[i]){
                        answer[i] = currentDigit + '0';
                        placed[i] = true;
                        positionsFound++;
                        foundForDigit++;
                    }
                }
                continue;
            }
            // Skip positions that are already filled (Version 3 Optimization)
            while(currentPos < 4 && placed[currentPos])
            {
                currentPos++;
            }
            if(currentPos >= 4)
            {
                currentDigit++;
                currentPos = 0;
                foundForDigit = 0;
                continue;
            }
            // Test current digit at current position (fill rest with known filler digit)
            string guess = "0000";
            guess[0] = filler + '0';
            guess[1] = filler + '0';
            guess[2] = filler + '0';
            guess[3] = filler + '0';
            guess[currentPos] = currentDigit + '0';  // Place digit at this position

            lastType = 2;  // Mark this as a position-finding guess
            lastDigit = currentDigit;
            lastPos = currentPos;

            return guess;
        }
    }
    // ===== PHASE 3: RETURN COMPLETE SOLUTION =====
    return string(answer);
}

bool eval(string code,string guess,char &rr,char &rw){
    string check="    ";
    rr=0,rw=0;
    //Check how many are right place
    for(int i=0;i<code.length();i++){
        if(code[i]==guess[i]){
            rr++;
            check[i]='x';
            guess[i]='x';
        }
    }
    //Check how many are wrong place
    for(int j=0;j<code.length();j++){
        for(int i=0;i<code.length();i++){
            if((i!=j)&&(code[i]==guess[j])&&(check[i]==' ')){
                rw++;
                check[i]='x';
                break;
            }
        }
    }
    
    //Found or not
    if(rr==4)return false;
    return true;
}

string set(){
    string code="0000";
    for(int i=0;i<code.length();i++){
        code[i]=rand()%10+'0';
    }
    return code;
}