#include <iostream>
#include <sstream>

std::string tolower(std::string str) {

    std::string lowerstr = "";
    for (int i; i < str.length(); i++) {
        lowerstr += tolower(str[i]);
    }
    return lowerstr;
}

bool isPalindroms(std::string word) {

    std::string lWord = tolower(word);

    int first = 0;
    int last = word.length() - 1;    //последний символ - нуль терминатор;

    while (first < last) {
        if (lWord[first] != lWord[last]) {
            return false;
        }
        first++;
        last++;
    }

    return true;
}


int main() {

	std::string str = "The tactical radar detected a fast racecar while the civic leader used a kayak to cross the river.";
	std::string delims = " ,.";

    std::string Words[100];    //массив для разделенных слов;
    int wordcount = 0;

    std::stringstream swords(str);    //счетчик количества разделенных слов;
    std::string text;  

    while (swords >> text) {

        Words[wordcount] = text;    //сохраняем каждое из отделенных слов в массив Words;
        wordcount++;
    }

    std::string palindromes[100];    //массив для найденных палиндромов, их кол-ва и позиций;
    int pCount = 0;
    int pPos[100];    

    for (int i = 0; i < wordcount; i++) {

        if (isPalindroms(Words[i])) {

            palindromes[pCount] = Words[i];
            pPos[pCount] = i;
            pCount++;
            std::cout << Words[i] << "(позиция " << std::endl
                << "длина " << Words[i].length() << ")" << std::endl;
        }
    }

    if (pCount == 0) {
        std::cout << "Палиндромов не найдено" << std::endl;
    }

    std::string LongestP[100];   //длинные палинромы (массив для них, позиций и кол-ва);
    int LPos[25];
    int LCount[25];

    std::string tPal[100];
    int tPos[50];

    for (int i = 0; i < pCount; i++) {

        tPal[i] = palindromes[i];
        tPos[i] = pPos[i];
    }

    for (int i = 0; i < pCount - 1; i++) {

        for (int j = 0; j < pCount - 1 - i; j++) {

            if (tPal[j].length() < tPal[j + 1].length()) {    //если длина палиндрома j меньше пал-ма j+1 - меняем местами:

                std::swap(tPal[j], tPal[j + 1]);
                std::swap(tPos[j], tPos[j + 1]);
            }

            else if (tPal[j].length() == tPal[j + 1].length() && tPos[j] > tPos[j + 1]) {    // такая же фигня с равной длиной, но разными позициями;

                std::swap(tPal[j], tPal[j + 1]);
                std::swap(tPos[j], tPos[j + 1]);
            }
        }

        int n = 3;
        int tCount = n;
        if (pCount < n) {

            tCount = pCount;
        }
        else {
            tCount = n;

            for (int i = 0; i < tCount; i++) {

                LongestP[i] = tPal[i];
                LPos[i] = tPos[i];
            }
        }

        std::cout << "Кол-во самых длинных пал-в" << tCount << std::endl;

        std::string sortedP[100];
        for (int i = 0; i < tCount; i++) {

            sortedP[i] = LongestP[i];
        }

        for (int i = 0; i < tCount - 1; i++){

            for (int j = 0; j < tCount - 1 - i; j++){

                if (sortedP[j] > sortedP[j + 1]){

                    swap(sortedP[j], sortedP[j + 1]);
                }
            }
        }

        std::string resultWords[100];

        for (int i = 0; i < wordcount; i++){

            resultWords[i] = Words[i];
        }

        for (int i = 0; i < tCount; i++) {

            int position = tPos[i];
            resultWords[position] = sortedP[i];
        }
        
        std::string result = "";
        for (int i = 0; i < wordcount; i++){

            result += resultWords[i];
            
            if (i < wordcount - 1){

                result += " ";
            }
        }

        std::cout << result << std::endl;
        return 0;
    }