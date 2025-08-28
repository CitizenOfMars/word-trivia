// names: Mark Pineda, Sidney Chan
// individual solution of Sidney with some edits and functions by mark
#include <stdio.h>
#include <string.h>
#include <stdlib.h> 
#include <time.h>
#define MAX 15
typedef char string20[21];
typedef char string30[31];




typedef struct clueTag{
  string30 relation;
  string30 relationValue;
} clueType;

struct wordTag {
  string20 word;
  clueType clues[10];
  int numClues;
};

// marks solution
/*	alSort sorts a string alphabetically
  @param temp - string to be sorted 
*/
void alSort(char temp[]){
  int i, j, num = strlen(temp);
  int lowIndex = 0;
  char chartemp;

  for (j = 0; j < num; j++){

    lowIndex = j;

    for (i = j + 1; i < num; i++){
      if (temp[i] < temp[lowIndex]){
        lowIndex = i;
      }
    }

    chartemp = temp[j];
    temp[j] = temp[lowIndex];
    temp[lowIndex] = chartemp;
  }
}
// marks solution
/*	countUnique counts how many unique letters are in the temp array/string
    @param temp - array/string to check
    @return - the number of unique letters present in the array 
*/

int countUnique(char temp[]){
  int nUnique = 1;
  int i, j;
  char temp2[300];

  strcpy(temp2, temp);
  alSort(temp2);

  for (i = 0; i < strlen(temp2); i++){

    for (j = i + 1; j < strlen(temp2); j++){

      if (temp2[i] != temp2[j]){

        i = j - 1;
        j = strlen(temp2);
        nUnique++;

      }

    }

  }



  return nUnique;
}

/*  sortDecreasing sorts the array in decreasing order
    @param arr - the array being sorted
    @param len - the length within array that will be sorted
*/

void sortDecreasing(int arr[], int len){
	int i, j, max;
	int temp;
	for (i = 0; i < len - 1; i++){
		max = i;
		for (j = i + 1; j < len; j++){
			if (arr[j] > arr[max])
				max = j;
		}
		temp = arr[i];
		arr[i] = arr[max];
		arr[max] = temp;
		
	}
}

/*  inArray returns 1 if key is found within the array
    @param arr - the array being scanned
    @param len - the length for how many elements in arr will be scanned
    @param key - the integer being searched for within arr
    @param return - 1 if found
*/

int inArray(int arr[], int len, int key){
	int i;
	for (i = 0; i < len; i++){
		if (key == arr[i])
			return 1;
	}
	return 0;
}

/*  duplicateSort sorts strings in order of decreasing number of duplicate letters
    @param temp - array of characters containing the first letter of each trivia word
    Pre-condition: wordCount is greater than zero
*/

void duplicateSort(char temp[]){
	int i, j, count, k;
	int countSuccess[150], index = 0;
	char sorted[150] = { };
	
	
		
		for (i = 0; i < strlen(temp); i++){
			count = 0;
			for (j = 0; j < strlen(temp); j++){
				if (temp[i] == temp[j]){
					count++;
				}
			}
			
				countSuccess[index++] = count;
			
		}
		
//		for (i = 0; i < index; i++)
//			printf("%d\n", countSuccess[i]);
		
		sortDecreasing(countSuccess, index);
		for (i = 0; i < index; i++)
//			printf("%d\n", countSuccess[i]);
	
		index = 0;
		for (k = 0; k < strlen(temp); k++){
		
		for (i = 0; i < strlen(temp); i++){
			count = 0;
			for (j = 0; j < strlen(temp); j++){
				if (temp[i] == temp[j]){
					count++;
				}
			}
			
				if (countSuccess[index] == count){
					sorted[index] = temp[i];
					index++;
				}
			
		}
	}
		strcpy(temp, sorted);
}

/*  isUniqueRowPossible returns 0 if unique rows can't be formed, 1 otherwise
    @param row - rows of the board
    @param temp - array of characters containing the first letter of each trivia word
    @param col - columns of the board
    @return - 1 if unique rows can be formed, 0 otherwise
    Pre-condition: row and wordCount is greater than zero
*/
// marks solution
int isUniqueRowPossible(char temp[], int row, int col){

  int i, j, k, l;
  int nUnique, isPossible;
  char temp2[300];
  char temp3[300];

  strcpy(temp2, temp);


  i = 0;
  nUnique = countUnique(temp2);
//  printf ("%s\n", temp2);

  while (nUnique >= col){

    duplicateSort (temp2);	
//  printf ("%s\n", temp2);

    for (j = 0, l = 0; l < col; j++){
    	
    	if (temp2[j] != '~'){

    	  temp3[l] = temp2[j];
    	  l++;
    	  temp2[j] = '~';
	
    	  for (k = j + 1; k < strlen(temp); k++){

    	    if (temp2[k] != temp3[l - 1]){
    	      j = k - 1;
    	      k = strlen(temp);
          
          
    	    }	
    	  }
    	}
      }
	  
	i++;
  	nUnique = countUnique(temp2);
	     
	}
//	printf ("%s\n", temp2);
	
	if (i >= row){
		isPossible = 1;
	} else {
		isPossible = 0;
	}
	
	return isPossible;
}

/*  displayBoard displays the board
    @param board - 2d array of characters, board to be played
    @param row - number of rows
    @param col - number of columns
*/

void displayBoard(char board[][MAX], int row, int col){
  int i, j;
  for (i = 0; i < row; i++)
    for (j = 0; j < col; j++)
      {
        printf("|%c| ", board[i][j]);
        if (j == col - 1)
          printf("\n");
      }

}

/*  getWord20 takes word from input and returns 1 if the word is less than 20 characters, 0 otherwise
    @param word - word to be inputted
    @return - 1 if the word is less than 20 characters, 0 otherwise
*/

int getWord20(string20 phrase){
  string20 temp;
  int valid = 1;
  int i = 0;
  temp[0] = '\0';
  char ch;

  scanf(" ");
  do {
    scanf("%c", &ch);
    temp[i] = ch;
    //printf(" %d ", i);
    i++;
  } while (ch != '\n' && ch != '\0');  
  i--;
  temp[i] = '\0';
  if (!(i < 20)){
    valid = 0;
  }
  if (valid){
    strcpy(phrase, temp);
    strcat(phrase, "\0");


  }
  else 
    phrase[0] = '\0';

  return valid;
}

/*  getWord30 takes word from input and returns 1 if the word is less than 30 characters, 0 otherwise
    @param word - word to be inputted
    @return - 1 if the word is less than 30 characters, 0 otherwise
*/

int getWord30(string30 phrase){
  string30 temp;
  int valid = 1;
  int i = 0;
  temp[0] = '\0';
  char ch;
  scanf(" ");
  do {
    scanf("%c", &ch);
    temp[i] = ch;
    i++;
  } while (ch != '\n' && ch != '\0');
  i--;
  temp[i] = '\0';
  if (!(i < 30)){
    valid = 0;
  }

  if (valid){
    strcpy(phrase, temp);
    strcat(phrase, "\0");

  }
  else 
    phrase[0] = '\0';
  return valid;
}

/*  linearSearch returns the index of the word in the wordList
    @param wordlist - list of words struct
    @param key - word to be searched
    @param n - number of words available / wordCount
    @return - index of the word in the wordList, -1 if not found
*/

int linearSearch (struct wordTag wordlist[], int n, string20 key){
  int count = -1;
  int i;

  for (i = 0; i < n; i++)
    {
      if (strcmp(wordlist[i].word, key) == 0)
        count = i;
    }

  return count;

}

/*  indexOfLastClue returns the index of the last clue in the word
    @param wordlist - list of trivia words 
    @param n - number of words available / wordCount
    @param key - word to be checked
    @return - the index of the last clue of the word
    Pre-condition: key is in wordlist
*/

int indexOfLastClue(struct wordTag wordlist[], int n, string20 key){
  int i = linearSearch(wordlist, n, key);
  int j;
  int indexOfClue;
  for (j = 0; j < 10; j++)
    {
      if (wordlist[i].clues[j].relation[0] == '\0')
        indexOfClue = j;
    }
  return indexOfClue;
}

/*  sortAlphabetical sorts the wordlist alphabetically bases on ASCII values
    @param wordlist - list of trivia words
    @param n - number of words available / wordCount
    @param array - array to put sorted values
*/

void sortAlphabetical(struct wordTag wordlist[], int n, string20 array[]){
  int i, j;
  int min;
  string20 temp;
  for (i = 0; i < n; i++){
    strcpy(array[i], wordlist[i].word);
  }


  for (i = 0; i < n - 1; i++)
    {
      min = i;
    for (j = i + 1; j < n; j++)
      {
        if (strcmp(array[j], array[min]) < 0)
          min = j;
      }
      strcpy(temp, array[min]);
      strcpy(array[min], array[i]);
      strcpy(array[i], temp);
    }

  for (i = 0; i < n; i++)
    printf("%s\n", array[i]);
}

/*  displayCluesOfWord displays the clues of the word in this format: <relation>: <relationValue>
    @param wordlist - list of trivia words
    @param wordCount - number of words available / wordCount
    @param key - display clues of this word
    Pre-condition: key is in wordList
*/

void displayCluesOfWord(struct wordTag wordlist[], int wordCount, string20 key) {
  int indexOfKey = linearSearch(wordlist, wordCount, key);
  int i;
  for (i = 0; i < wordlist[indexOfKey].numClues; i++){
    printf("%s: %s\n", wordlist[indexOfKey].clues[i].relation, wordlist[indexOfKey].clues[i].relationValue);
  }

}

/*  displayCluesOfWordWithSpace displays the clues of the word in this format: <3spaces><relation>: <relationValue>
    @param wordlist - list of trivia words
    @param wordCount - number of words available / wordCount
    @param key - display clues of this word
    Pre-condition: key is in wordlist
*/

void displayCluesOfWordWithSpace(struct wordTag wordlist[], int wordCount, string20 key) {
  int indexOfKey = linearSearch(wordlist, wordCount, key);
  int i;
  for (i = 0; i < wordlist[indexOfKey].numClues; i++){
    printf("   %s: %s\n", wordlist[indexOfKey].clues[i].relation, wordlist[indexOfKey].clues[i].relationValue);
  }

}

/*  displayCluesOfWordWithNo diaplays the clues of the word in this format: <number>. <relation>: <relationValue>
    @param wordlist - list of trivia words
    @param wordCount - number of words available / wordCount
    @param key - display clues of this word
    Pre-condition: key is in wordlist
*/

void displayCluesOfWordWithNo(struct wordTag wordlist[], int wordCount, string20 key) {
  int indexOfKey = linearSearch(wordlist, wordCount, key);
  int i;
  for (i = 0; i < wordlist[indexOfKey].numClues; i++){
    printf("%d. %s: %s\n", i+1, wordlist[indexOfKey].clues[i].relation, wordlist[indexOfKey].clues[i].relationValue);
  }

}

/*  deleteWord deletes a word in from the trivia of words
    @param wordlist - list of trivia words
    @param wordCount - number of words available / wordCount
    @param key - word to be deleted
    Pre-condition: key is in wordlist
*/

void deleteWord(struct wordTag wordlist[], int *wordCount, string20 key){
  int index = linearSearch(wordlist, *wordCount, key);
  int i;
  if (linearSearch(wordlist, *wordCount, key) != -1)
  {
    for (i = index; i < *wordCount; i++){
      wordlist[i] = wordlist[i+1];
    }
    (*wordCount)--;

  }
  else 
    printf("Word not found\n");
}

/*  deleteClue deletes a clue from the clues of the word
    @param wordlist - list of trivia words
    @param wordCount - number of words available / wordCount
    @param key - word to be deleted
    @param index - index of the clue to be deleted
    Pre-condition: key is in wordlist
*/

void deleteClue(struct wordTag wordlist[], int wordCount, string20 key, int index){
  int indexOfWordlist = linearSearch(wordlist, wordCount, key);
  int i;
  for (i = index; i < wordlist[indexOfWordlist].numClues; i++){
    wordlist[indexOfWordlist].clues[i] = wordlist[indexOfWordlist].clues[i+1];
  }
  wordlist[indexOfWordlist].numClues--;
}

/*  mightAddTxt puts .txt if user did not put it in filename
    @param filename - filename to be checked
*/

void mightAddTxt(string30 fileName){
  string30 txt = ".txt";
  string30 last4char;
  int lastIndex = strlen(fileName) - 1;
  int i;
  int j = 0;
  for (i = lastIndex - 3; i <= lastIndex; i++){
    last4char[j++] = fileName[i];
  }
  if (strcmp(last4char, txt) != 0){
    strcat(fileName, ".txt");
  }

}

/*  getfpWord reads the word from the file for string20 word
    @param fp - file pointer
    @param tempWord - variable to store the word
*/

void getfpWord(FILE *fp, string20 tempWord){
  int indexTempWord = 0;
  tempWord[0] = '\0';
  char tempCh;
  do{
      fscanf(fp, "%c", &tempCh);
      tempWord[indexTempWord++] = tempCh;
  } while (tempCh != '\n' && tempCh != '\0');
  tempWord[indexTempWord - 1] = '\0';
}

/*  getfpWord30 reads the word from the file for string30 word
    @param fp - file pointer
    @param tempWord - variable to store the word
*/

void getfpWord30(FILE *fp, string30 tempWord){
  int indexTempWord = 0;
  tempWord[0] = '\0';
  char tempCh;
  do{
      fscanf(fp, "%c", &tempCh);
      tempWord[indexTempWord++] = tempCh;
  } while (tempCh != '\n' && tempCh != '\0');
  tempWord[indexTempWord - 1] = '\0';
}

/*  fpWsemicolon reads the word from the file for string30 word, removing the semicolon at the end
    @param fp - file pointer
    @param tempWord - variable to store the word
*/

void fpWsemicolon(FILE *fp, string30 tempWord){
  int indexTempWord = 0;
  tempWord[0] = '\0';
  char tempCh;
  do{
      fscanf(fp, "%c", &tempCh);
      tempWord[indexTempWord++] = tempCh;
  } while (tempCh != ':');
  tempWord[indexTempWord - 1] = '\0';
}

/*  importWords imports the trivia words from the file to the program, overwriting trivia words in the program if the word imported exists in the program
    @param wordlist - list of trivia words where the trivia are stored
    @param wordCount - number of words available / wordCount
    @param fileName - filename of the file to be opened
*/

void importWords(struct wordTag wordlist[], int *wordCount, string30 fileName){
  string30 dump, tempStr30, temp2Str30;
  FILE *fp;
  string20 temp;
  //int i;
  fp = fopen(fileName, "r");
  while(fscanf(fp, "%s", dump) == 1){
    if(strcmp(dump, "Object:") == 0){
      fscanf(fp, " ");
      getfpWord(fp, temp);
      if (linearSearch(wordlist, *wordCount, temp) == -1){
      strcpy(wordlist[*wordCount].word, temp);
      //printf("Object: %s\n", word[wordCount].word);
      (*wordCount)++;
      }

    }
  }
  fclose(fp);
  fp = fopen(fileName, "r");
  while(fscanf(fp, "%s", dump) == 1){ // import clues
    //printf("dump: %s\n", dump);
    if(strcmp(dump, "Object:") == 0){
      fscanf(fp, " ");
      getfpWord(fp, temp);
      wordlist[linearSearch(wordlist, *wordCount, temp)].numClues = 0;
    }
    else{
      if (dump[strlen(dump) - 1] != ':'){
        fpWsemicolon(fp, tempStr30);
      }
      strcpy(temp2Str30, dump);

      if (dump[strlen(dump) - 1] != ':')
        strcat(temp2Str30, tempStr30);
      if (temp2Str30[strlen(dump) - 1] == ':')
        temp2Str30[strlen(dump) - 1] = '\0';

     // printf(" relation: %s ", temp2Str30);
      strcpy(wordlist[linearSearch(wordlist, *wordCount, temp)].clues[wordlist[linearSearch(wordlist, *wordCount, temp)].numClues].relation, temp2Str30);
      fscanf(fp, " ");
      getfpWord30(fp, tempStr30);
      //printf(" relationVal: %s\n", tempStr30);
      strcpy(wordlist[linearSearch(wordlist, *wordCount, temp)].clues[wordlist[linearSearch(wordlist, *wordCount, temp)].numClues].relationValue, tempStr30);
      wordlist[linearSearch(wordlist, *wordCount, temp)].numClues++;
    }
  } // end of loop
  fclose(fp);
}
/*  impNoOverwrite imports words without overwriting existing ones
    @param wordlist - list of trivia words where the trivia are stored
    @param wordCount - number of words available / wordCount
    @param fileName - name of file to open
*/

void impNoOverwrite(struct wordTag wordlist[], int *wordCount, string30 fileName){
  string30 dump, tempStr30, temp2Str30;
  FILE *fp;
  string20 temp;
  int clue01;
  fp = fopen(fileName, "r");
  while(fscanf(fp, "%s", dump) == 1){
    if(strcmp(dump, "Object:") == 0){
      fscanf(fp, " ");
      getfpWord(fp, temp);
      if (linearSearch(wordlist, *wordCount, temp) == -1){
      strcpy(wordlist[*wordCount].word, temp);
      //printf("Object: %s\n", word[wordCount].word);
      (*wordCount)++;
      }

    }
  }
  fclose(fp);
  fp = fopen(fileName, "r");
  while(fscanf(fp, "%s", dump) == 1){ // import clues
    //printf("dump: %s\n", dump);
    if(strcmp(dump, "Object:") == 0){
      fscanf(fp, " ");
      getfpWord(fp, temp);
      if (wordlist[linearSearch(wordlist, *wordCount, temp)].numClues == 0)
        clue01 = 0;
      else 
        clue01 = 1;

    }

    else if (clue01 == 0){
      if (dump[strlen(dump) - 1] != ':'){
        fpWsemicolon(fp, tempStr30);
      }
      strcpy(temp2Str30, dump);

      if (dump[strlen(dump) - 1] != ':')
        strcat(temp2Str30, tempStr30);
      if (temp2Str30[strlen(dump) - 1] == ':')
        temp2Str30[strlen(dump) - 1] = '\0';
	
     // printf(" relation: %s ", temp2Str30);
      strcpy(wordlist[linearSearch(wordlist, *wordCount, temp)].clues[wordlist[linearSearch(wordlist, *wordCount, temp)].numClues].relation, temp2Str30);
      fscanf(fp, " ");
      getfpWord30(fp, tempStr30);
      //printf(" relationVal: %s\n", tempStr30);
      strcpy(wordlist[linearSearch(wordlist, *wordCount, temp)].clues[wordlist[linearSearch(wordlist, *wordCount, temp)].numClues].relationValue, tempStr30);
      wordlist[linearSearch(wordlist, *wordCount, temp)].numClues++;
    }
  } // end of loop
  fclose(fp);
}

/*	clearWords clears the trivia words and clues
  @param wordlist - list of trivia words
  @param *wordCount - number of words available / wordCount to be set to zero
*/

void clearWords(struct wordTag wordlist[], int *wordCount) {
  int i, j;
  for (i = 0; i < *wordCount; i++){

              for (j = 0; j < 10; j++){
                wordlist[i].clues[j].relation[0] = '\0';
                wordlist[i].clues[j].relationValue[0] = '\0';

              }
              wordlist[i].numClues = 0;

            }
            *wordCount = 0;
}

/*	checkBoard returns 0 for lose, returns 1 for win, return 2 for continue 
  @param row - number of rows
  @param col - number of columns
  @param board - 2d array of characters, board to be played
  @return - 0 for lose, returns 1 for win, return 2 for continue 
*/

int checkBoard(char board[][MAX], int row, int col){
  int i, j;
  int countwin, countlose;
  // checking for lose
  for (i = 0; i < row; i++){ 
    countlose = 0;
    for (j = 0; j < col; j++){
      if (board[i][j] == '-')
        countlose++;
    }
    if (countlose == col)
      return 0;
  }

  // checking for win
  countwin = 0;
  for (i = 0; i < row; i++){
    for (j = 0; j < col; j++){
      if (board[i][j] == '*'){
        countwin++;
        j = col;
      }
    }
  }
  if (countwin == row)
    return 1;

  return 2;
}
/*	rowInd tells the index of the row and returns it
  @param letter - letter that the player chose
  @param col - how many columns the board has
  @param gameRow - row of the player in game
  @param board - playing board of the game
  @return - index of the row
*/

int rowInd(char letter, char board[MAX][MAX], int col, int gameRow){
  int letrInd = -1, i;
  for (i = 0; i < col; i++){
        if (letter == board[gameRow][i])
          letrInd = i;
  }
  return letrInd;
}


int main() {
  int i,j, k, l, gameRow, gameRowInd, gameNumClues, gClueInd;
  string20 gAns, UserAns;
  int menuPrompt, adminMenuPrompt;
  int indexOfClue, validWord, indexWord, wordFound, numOfPlayer;
  int row, col, inArr, randNum, uniqueInRow, TimesPlayed = 0, p1score = 0, p2score = 0;
  int wordCount = 0;
  char board[MAX][MAX] = { };
  string20 sortedWords[150];
  string20 userWordInput, temp, wordBoard[MAX][MAX], randWord;
  struct wordTag word[150];
  char UI, letter, tempUnique[150];
  string30 fileName;
  FILE *fp, *fp2;
  string30 dump;
  


  srand(time(NULL));

  do {
    printf("-----------\n| Trivia |\n-----------\n\n");
    printf("1. Game\n");
    printf("2. Admin\n");
    printf("3. Exit\n");
    scanf("%d", &menuPrompt);


    if (menuPrompt == 1) {
      // Game here
      
      
      

      do {
        printf("1 player or 2 players?: ");
        scanf("%d", &numOfPlayer);
        if (numOfPlayer != 1 && numOfPlayer != 2){
          printf("Invalid input\n");
        }
      } while (numOfPlayer != 1 && numOfPlayer != 2);

      printf("File to use: ");
      scanf("%s", fileName);
      mightAddTxt(fileName);
      // import
      fp = fopen(fileName, "r");
      if (fp != NULL){ // if filename exists

        importWords(word, &wordCount, fileName);
      
      do{

      do{ // ask for rows and columns
        printf("How many rows would you like to play with? (1-15): ");
        scanf("%d", &row);
        printf("How many columns would you like to play with (1-15): ");
        scanf("%d", &col);
        if (row > 15 || col > 15 || row < 1 || col < 1){
          printf("Invalid input\n");
        }


      } while(row > 15 || col > 15 || row < 1 || col < 1);
      
      

      for (i = 0; i < wordCount; i++){ // make a string out of starting letters of the trivia words
        tempUnique[i] = word[i].word[0];
    }
    tempUnique[i] = '\0'; // null at the end of string
    //printf("%s", tempUnique);
    
      if (row * col > wordCount){ // if rows x columns > number of words, there is not enough words  
        printf("Not enough words to fill the board\n");
        clearWords(word, &wordCount);
        UI = 'n'; // to get out of the game phase and go back to main menu 
      }
      else if(isUniqueRowPossible(tempUnique, row, col) == 0){ // if unique rows can't be made
        printf("Cannot make unique rows\n");
        
      }
//      else if (row == 1 && col == 1){
//      	printf("this execute");
//	  }
      

      else{// game starts if its possible to put unique letters in a row 
	
      if (numOfPlayer == 1){ // single player game
      
        do{ 
        
			
              for (i = 0; i < row; i++){ // put unique starting letters from word[].word into each row of board 
                for (j = 0; j < col; j++){
                  do { // check if unique in array and unique in row
                    inArr = 0;

                    randNum = rand() % wordCount; // random number from 0 - wordCount - 1
                    strcpy(randWord, word[randNum].word);
                    for (k = 0; k < row; k++){ // unique in array
                      for (l = 0; l < col; l++){
                        if (strcmp(randWord, wordBoard[k][l]) == 0){
                          inArr = 1;
                        }


                      }
                    }

                  } while (inArr == 1); // to make unique words only allowed in the array
                  strcpy(wordBoard[i][j], randWord);
                }
              }
          
//                for (i = 0; i < row; i++){ 
//                  	for (j = 0; j < col; j++){
//                  		printf("%s ", wordBoard[i][j]);
//                  	}
//                  	printf("\n");
//                  }
              uniqueInRow = 1;
        
			  
              for (i = 0; i < row; i++){
                for (k = 0; k < col - 1; k++){
                  for (l = k + 1; l < col; l++){


                      if (wordBoard[i][k][0] == wordBoard[i][l][0]){
                        uniqueInRow = 0;
                        l = col;
                        k = col - 1;
                }
              }
            }
          }
      	
          if (uniqueInRow == 0){ // clear if not unique
            for (i = 0; i < row; i++){
              for (j = 0; j < col; j++){
                wordBoard[i][j][0] = '\0';
              }
            }
          }
            } while (uniqueInRow == 0); // to make sure that row is unique also

              for (i = 0; i < row; i++){ // wordBoard start letters to board
                for (j = 0; j < col; j++){
                  board[i][j] = wordBoard[i][j][0];
                }
              }
              gameRow = 0; // this is the index of the row that the game is on
              do {

                displayBoard(board, row, col);
                printf("Choose a letter from row %d: ", gameRow + 1);
                scanf(" %c", &letter);
                gameRowInd = rowInd(letter, board, col, gameRow); // find the column of the letter which the player chose in the row 
                if (gameRowInd == -1){
                  printf("Invalid letter\n");
            }

            else{
              gameNumClues = word[linearSearch(word, wordCount, wordBoard[gameRow][gameRowInd])].numClues; /* number of clues 
			  in the word that the player chose */
              gClueInd = rand() % gameNumClues; // random number from 0 to number of clues in that word minus 1
              strcpy(gAns, word[linearSearch(word, wordCount, wordBoard[gameRow][gameRowInd])].word); // the answer in gAns
              printf("%s: %s\n", word[linearSearch(word, wordCount, wordBoard[gameRow][gameRowInd])].clues[gClueInd].relation, 
                       word[linearSearch(word, wordCount, wordBoard[gameRow][gameRowInd])].clues[gClueInd].relationValue); // prints a random clue
              //printf("%s\n", gAns);
            printf("Guess: "); 
              getWord20(UserAns); // players guess
              if (strcmp(UserAns, gAns) == 0){ // if correct
                board[gameRow++][gameRowInd] = '*'; 
            }
            else{ // if wrong
              board[gameRow][gameRowInd] = '-';
            }

            }

              } while (checkBoard(board, row, col) == 2);
              if (checkBoard(board, row, col) == 0){
                printf("\nYou lose\n");
          }
          else{
            printf("\nYou win\n");
          } // end
        for (i = 0; i < row; i++){ // clear string board
          for (j = 0; j < col; j++){
            wordBoard[i][j][0] = '\0';
          }
        }
      }
      else{ // 2 player
      p1score = 0;
      p2score = 0;
      do{
    do{
      

        for (i = 0; i < row; i++){ // put unique starting letters from word[].word into each row of board 
          for (j = 0; j < col; j++){
            do { // check if unique in array and unique in row
              inArr = 0;

              randNum = rand() % wordCount;
              strcpy(randWord, word[randNum].word);
              for (k = 0; k < row; k++){ // unique in array
                for (l = 0; l < col; l++){
                  if (strcmp(randWord, wordBoard[k][l]) == 0){
                    inArr = 1;
                  }


                }
              }

            } while (inArr == 1);
            strcpy(wordBoard[i][j], randWord);
          }
        }
//        for (i = 0; i < row; i++){ 
//          	for (j = 0; j < col; j++){
//          		printf("%s ", wordBoard[i][j]);
//          	}
//          	printf("\n");
//          }
        uniqueInRow = 1;
        for (i = 0; i < row && uniqueInRow == 1; i++){
          for (k = 0; k < col - 1; k++){
            for (l = k + 1; l < col; l++){
                if (wordBoard[i][k][0] == wordBoard[i][l][0]){
                  uniqueInRow = 0;
                  l = col;
                  k = col - 1;
                }
        }
      }
    }
      if (uniqueInRow == 0){
        for (i = 0; i < row; i++){
          for (j = 0; j < col; j++){
            wordBoard[i][j][0] = '\0';
          }
       }
      }
        
      
      } while (uniqueInRow == 0); // end

        for (i = 0; i < row; i++){
          for (j = 0; j < col; j++){
            board[i][j] = wordBoard[i][j][0];
          }
        }
        gameRow = 0;
        printf("Player %d's turn\n", TimesPlayed + 1);
        do {

          displayBoard(board, row, col);
          printf("Choose a letter from row %d: ", gameRow + 1);
          scanf(" %c", &letter);
          gameRowInd = rowInd(letter, board, col, gameRow);
          if (gameRowInd == -1){
            printf("Invalid letter\n");
      }

      else{
        gameNumClues = word[linearSearch(word, wordCount, wordBoard[gameRow][gameRowInd])].numClues;
        gClueInd = rand() % gameNumClues;
        
        strcpy(gAns, word[linearSearch(word, wordCount, wordBoard[gameRow][gameRowInd])].word);
        printf("%s: %s\n", word[linearSearch(word, wordCount, wordBoard[gameRow][gameRowInd])].clues[gClueInd].relation, 
                 word[linearSearch(word, wordCount, wordBoard[gameRow][gameRowInd])].clues[gClueInd].relationValue);
        //printf("%s\n", gAns);
        printf("Guess: "); 
        
        getWord20(UserAns);
        
      if (strcmp(UserAns, gAns) == 0){ // if the player gets answer correct, add 1 to score, if not, subtract 1
        board[gameRow++][gameRowInd] = '*';
        if (TimesPlayed == 0){
          p1score++;
        }
        else {
          p2score++;
        }
      }
      else{
        board[gameRow][gameRowInd] = '-';
        if (TimesPlayed == 0){
          p1score--;
        }
        else {
          p2score--;
        }
      }

      }
      //printf("%d", checkBoard(board, row, col));
        } while (checkBoard(board, row, col) == 2);
        TimesPlayed++;
        for (i = 0; i < row; i++){
          for (j = 0; j < col; j++){
            wordBoard[i][j][0] = '\0';
          }
        }
      } while (TimesPlayed != 2);
    printf("Player 1 score: %d\n", p1score);
    printf("Player 2 score: %d\n", p2score);
    TimesPlayed = 0;
    if (p1score > p2score){
      printf("Player 1 wins!\n");
    }
    else if (p1score == p2score){
      printf("It's a tie!\n");
    }
    else {
      printf("Player 2 wins!\n");
    }
    p1score = 0;
    p2score = 0;
      }
    printf("Play again? (Y for yes, another symbol for no): ");
    scanf(" %c", &UI);
    if (UI != 'Y' && UI != 'y'){
      clearWords(word, &wordCount);
    }
    if (UI == 'Y' || UI == 'y'){
    
      for (i = 0; i < row; i++){
        for (j = 0; j < col; j++){
          board[i][j] = '\0';
        }
      }
    }
    }
      } while (UI == 'Y' || UI == 'y');
    }
    else{
      fprintf(stderr, "Error: File not found\n\n");
  }


    }
    else if (menuPrompt == 2) {
      // Settings here I think
      do {
      printf("1. Add word\n");
      printf("2. Add trivia\n");
      printf("3. Modify entry\n");
      printf("4. Delete word\n");
      printf("5. Delete clue\n");
      printf("6. View words\n");
      printf("7. View clues\n");
      printf("8. Export\n");
      printf("9. Import\n");
      printf("10. Back to main menu\n");
      printf("User input (1-10): ");
      scanf("%d", &adminMenuPrompt);
        switch(adminMenuPrompt){
          case 1:
            // Add word, if the word is valid (unique), add it to the struct member word, increment wordCount
            printf("Enter word: ");
            validWord = getWord20(word[wordCount].word);
            if (validWord == 1 && linearSearch(word, wordCount, word[wordCount].word) == -1)
            {
              word[wordCount].numClues = 0;
              do{
              printf("Relation: ");
              getWord30(word[wordCount].clues[word[wordCount].numClues].relation);
              printf("Relation Value: ");
              getWord30(word[wordCount].clues[word[wordCount].numClues++].relationValue);
              printf("Would you like to add another clue? (Press Y to add another clue, press enter or another symbol to stop): ");
              scanf("%c", &UI);
              } while (UI == 'Y' || UI == 'y');
              wordCount++;
            }

            else
              printf("Invalid word\n");
          //  printf("Wordcount: %d", wordCount);


            break;
          case 2:
            for (i = 0; i < wordCount; i++)
              printf("%s\n", word[i].word); // specs dont say to display words but it makes it easier for the user if words are shown
            do{
             if (wordCount != 0) 
             {
               printf("What word would you like to add a clue to? ");

               getWord20(userWordInput);
             }


            // check if word user chooses is in the word list

            if (wordCount == 0)
              printf("No words to add a clue to\n");
            else if (linearSearch(word, wordCount, userWordInput) == -1)
              printf("Word not found\n");

            } while(linearSearch(word, wordCount, userWordInput) == -1 && wordCount != 0);


            // add clue


            if (linearSearch(word, wordCount, userWordInput) != -1 && wordCount != 0){


            indexOfClue = word[linearSearch(word, wordCount, userWordInput)].numClues;
            if (indexOfClue > 9) // if there are 10 clues already
            {
              printf("The limit has been reached, you cannot put anymore clues\n");
            }
            else{
            printf("Enter relation: "); 
            getWord30(word[linearSearch(word, wordCount, userWordInput)].clues[indexOfClue].relation); 
            printf("Enter relation value: ");
            getWord30(word[linearSearch(word, wordCount, userWordInput)].clues[indexOfClue].relationValue); 
            word[linearSearch(word, wordCount, userWordInput)].numClues++;
            }

            }

            break;
          case 3:
            // Modify entry

            sortAlphabetical(word, wordCount, sortedWords); // sort alphabetcal and put in another array to preserve real order
            temp[0] = '\0';

            printf("Enter word to modify: ");
            validWord = getWord20(userWordInput); // word that user wants to edit is userWordInput


              if (linearSearch(word, wordCount, userWordInput) == -1 || validWord == 0)
              {
                printf("Invalid Word\n");
                UI = 'x';
              }
              else
              {
                do{
                  do{
            printf("What would you like to modify? (W for word, C for clues, X to exit) \n");
            scanf(" %c", &UI);
            if (UI != 'W' && UI != 'C' && UI != 'X' && UI != 'w' && UI != 'c' && UI != 'x'){
            	printf("Wrong input\n");
			}
                  } while (UI != 'W' && UI != 'C' && UI != 'X' && UI != 'w' && UI != 'c' && UI != 'x');
            //-------------------------------------------------------------
            if (UI == 'W' || UI == 'w') // modify word
            {
              printf("Enter new word: ");
              validWord = getWord20(temp); // temp is new word of user
              if (validWord == 1 && linearSearch(word, wordCount, temp) == -1)
                strcpy(word[linearSearch(word, wordCount, userWordInput)].word, temp);
              else 
                printf("Invalid word\n");

            }
            else if (UI == 'C' || UI == 'c') // modify clues
            {

              displayCluesOfWordWithNo(word, wordCount, userWordInput);
              printf( "Enter clue number to modify: "); // ask for clue number based on displayed clues
              scanf("%d", &indexOfClue);
              if (indexOfClue > word[linearSearch(word, wordCount, userWordInput)].numClues || indexOfClue < 1)
                printf("Invalid clue number\n"); 
              else{
                indexOfClue--;
                printf("Modify Relation or Relation Value? (R for Relation, V for Relation Value, X to exit)\n");
                scanf(" %c", &UI);
                if (UI == 'R' || UI == 'r'){
                  printf("Enter new relation: ");
                  getWord30(word[linearSearch(word, wordCount, userWordInput)].clues[indexOfClue].relation);
                }
                else if (UI == 'V' || UI == 'v') {
                  printf("Enter new relation value: ");
                  getWord30(word[linearSearch(word, wordCount, userWordInput)].clues[indexOfClue].relationValue);
                }

              }

            }

            } while (UI != 'X' && UI != 'x');
              }



            break;
          case 4:
            // Delete word 
            sortAlphabetical(word, wordCount, sortedWords);

            if (wordCount == 0)
              printf("No words to delete\n");
            else{
              printf("Which word would you like to delete? ");
              getWord20(userWordInput);
              deleteWord(word, &wordCount, userWordInput);
            }

            break;
          case 5:
            // Delete clue
            sortAlphabetical(word, wordCount, sortedWords);

            if (wordCount == 0)
              printf("No words to delete\n");
            else{
              printf("Which word would you like to delete a clue from? ");
              getWord20(userWordInput);
              if (linearSearch(word, wordCount, userWordInput) == -1){
                printf("Word not found\n");
              }
              else{
                displayCluesOfWordWithNo(word, wordCount, userWordInput);
                printf( "Enter clue number to delete: ");
                scanf("%d", &indexOfClue);
                if (indexOfClue < 1 || indexOfClue > word[linearSearch(word, wordCount, userWordInput)].numClues){
                  printf( "Invalid clue number\n");
                }
                else{
                  indexOfClue--;
                  deleteClue(word, wordCount, userWordInput, indexOfClue); 
                }

              }

            }

            break;
          case 6:
            // View words
            sortAlphabetical(word, wordCount, sortedWords); // also displays the words with \n at the end
            printf("-----------\n");
            if (wordCount == 0)
              printf("No words to display\n");
            for (i = 0; i < wordCount;)
              {
                // display all relation and relation value of a word
                printf("%s\n", sortedWords[i]);

                displayCluesOfWord(word, wordCount, sortedWords[i]);

                printf("\n");
                do {
                  printf("Press N to go to the next, P to go to the previous, or X to exit: ");
                  scanf(" %c", &UI);
                } while (UI != 'N' && UI != 'P' && UI != 'X' && UI != 'n' && UI != 'p' && UI != 'x');
                if (UI == 'N' || UI == 'n'){
                  if (i + 1 < wordCount) // wont count above wordCount
                    i++;
                }
                else if (UI == 'P' || UI == 'p'){
                  if (i > 0) // so i wont be negative
                    i--;
                }
                else 
                  i = wordCount; // break out of loop
              }
            break;
          case 7:
            // View clues
            for (i = 0; i < wordCount; i++)
              printf("%s\n", word[i].word);
            printf("Which word would you like to view the clues of? ");
            getWord20(userWordInput);
            indexWord = linearSearch(word, wordCount, userWordInput);
            if (indexWord == -1){
              printf("Word not found\n");
            }
            else{
              printf("Object: %s\n", word[indexWord].word);
              displayCluesOfWordWithSpace(word, wordCount, userWordInput);
            }
            break;
          case 8:

            if (wordCount == 0){ // if no words to export
              printf("No words\n");
            }
            else{
              printf("Enter file name: ");
              scanf("%s", fileName);
              mightAddTxt(fileName); // if user doesnt put .txt at the end, it automatically puts, but if they do, it doesnt mind the file name

              fp = fopen(fileName, "w");
              for (i = 0; i < wordCount; i++){ // word
                fprintf(fp, "Object: %s\n", word[i].word);
                for (j = 0; j < word[i].numClues; j++){ // clues
                  fprintf(fp, "%s: %s\n", word[i].clues[j].relation, word[i].clues[j].relationValue);
                }
                fprintf(fp, "\n");
              }

              fclose(fp);
            }
            break;
          case 9: // wait this ones still not complete
            // Import
            printf("Enter file name: ");
            scanf("%s", fileName);
            mightAddTxt(fileName); // if user doesnt put .txt at the end, it automatically puts, but if they do, it doesnt mind the file name
            fp2 = fopen(fileName, "r");

            if (fp2 == NULL) 
              fprintf(stderr, "Error: File not found\n");
            else{

              wordFound = 0;
              while(fscanf(fp2, "%s", dump) == 1 && wordFound == 0) {
                if(strcmp(dump, "Object:") == 0)
                {

                  fscanf(fp2, " ");
                  getfpWord(fp2, temp);

                //  printf("%s\n", temp); // testing
                  if (linearSearch(word, wordCount, temp) != -1){ // if there is a word found in the program, ask user
                    wordFound = 1;
                    do{
                    printf("Do you want existing data to be overwritten? (Y for yes, N for no): ");
                    scanf(" %c", &UI);
                      if (UI != 'Y' && UI != 'N' && UI != 'y' && UI != 'n')
                        printf("Invalid input\n");
                    } while (UI != 'Y' && UI != 'N' && UI != 'y' && UI != 'n');
                  }
                }
              }
              fclose(fp2);

              if (wordFound == 0){
                 importWords(word, &wordCount, fileName);

              }

              else if (wordFound == 1 && (UI == 'Y' || UI == 'y')){

                importWords(word, &wordCount, fileName);
             }
             else if (wordFound == 1 && (UI == 'N' || UI == 'n')){
                impNoOverwrite(word, &wordCount, fileName);
             }

              }
              break;
          case 10:
            // Exit
            // clear words
            clearWords(word, &wordCount);


            break;
            }

      } while (adminMenuPrompt != 10);
    }
    else if (menuPrompt != 3) {
      printf("Invalid input, please try again.\n");
    }
  } while (menuPrompt != 3);

  return 0;
}


