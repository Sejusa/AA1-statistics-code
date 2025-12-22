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

	float punctuationsSum = startingNumber;
	for (short i = startingNumber; i < punctuationData.size(); i++) { //We sum all our numbers on our .txt
		punctuationsSum += punctuationData[i];
	}

	punctuationsSum = average(punctuationsSum, punctuationData.size());
	std::cout << "The population average is: " << punctuationsSum << "\n" << std::endl;

	std::random_device rd; //Obtain a random seed from the hardware
	std::mt19937 g(rd()); //Initialize the random number engine with the seed
	float experimentalAverage = startingNumber;

	for (short i = startingNumber; i < numberOfIterations; i++) {
		std::shuffle(punctuationData.begin(), punctuationData.end(), g); //We shuffle de data inside punctuationData and later will select the first 30 numbers.
		float sampleSum = startingNumber;

		for (short j = startingNumber; j < sampleSize; j++) {
			sampleSum += punctuationData[j];
		}

		//We will use this later to calculate the experimental average, that's why I don't put it below, it will change the actual iteration value.
		experimentalAverage += average(sampleSum, sampleSize);
		std::cout << "Iteration " << i + 1 << " " << average(sampleSum, sampleSize) << std::endl;
	}

	experimentalAverage = average(experimentalAverage, numberOfIterations);
	std::cout << "\nExperimental Average: " << experimentalAverage << std::endl;
	std::cout << "\nEl error es de " << punctuationsSum - experimentalAverage << "." << std::endl;
}