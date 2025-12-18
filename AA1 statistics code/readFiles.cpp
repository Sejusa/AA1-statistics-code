#include <fstream>
#include <iostream>
#include "statistics.h"
#include <vector>
#include <algorithm> //std::shuffle
#include <random> //random_device y mt19937

#define startingNumber 0
#define numberOfIterations 10
#define sampleSize 30

void readPunctuationFile() {
	std::vector<float> punctuationData;
	float data;

	std::ifstream file;
	file.open("punctuations.txt");
	
	if (file.is_open()) {
		while (file >> data) { //We go through each row
			punctuationData.push_back(data);
		}
	}

	else {
		std::cerr << "The archive doesn't exists." << std::endl;
	}

	file.close();

	std::random_device rd; //Obtain a random seed from the hardware
	std::mt19937 g(rd()); //Initialize the random number engine with the seed

	for (short i = startingNumber; i < numberOfIterations; i++) {
		std::shuffle(punctuationData.begin(), punctuationData.end(), g); //We shuffle de data inside punctuationData and later will select the first 30 numbers.
		float sampleSum = startingNumber;

		for (short j = startingNumber; j < sampleSize; j++) {
			sampleSum += punctuationData[j];
		}

		std::cout << average(sampleSum, sampleSize) << std::endl;
	}
}