#include "givenA1.h"

int main(int argc, char *argv[]) {
  struct Animal dataZoo [NUM_SAMPLES];
  int fileRead = -1;
  int k = 5;
  int choice = 1;
  int hammingDistance, whichDistanceFunction, predictedClass;
  float euclideanDistance, jaccardSimilarity, accuracy;
  int vector1[NUM_FEATURES] = {1,1,1,0,1,0,1,1,1,0,0,0,0,1,1,1};
  int vector2[NUM_FEATURES] = {1,0,0,1,0,0,1,1,1,1,0,0,4,0,0,1};
  int kNearestNeighbors[NUM_SAMPLES];
  struct Animal testData[NUM_TEST_DATA] = {{"calf",{1,0,0,1,0,0,0,1,1,1,0,0,4,1,1,1},1},
                                           {"cheetah",{1,0,0,1,0,0,1,1,1,1,0,0,4,1,0,1},1},
                                           {"crab",{0,0,1,0,0,1,1,0,0,0,0,0,4,0,0,0},7},
                                           {"dogfish",{0,0,1,0,0,1,1,1,1,0,0,1,0,1,0,1},4},
                                           {"elephant",{1,0,0,1,0,0,0,1,1,1,0,0,4,1,0,1},1},
                                           {"flamingo",{0,1,1,0,1,0,0,0,1,1,0,0,2,1,0,1},2},
                                           {"fruitbat",{1,0,0,1,1,0,0,1,1,1,0,0,2,1,0,0},1},
                                           {"gnat",{0,0,1,0,1,0,0,0,0,1,0,0,6,0,0,0},6},
                                           {"gorilla",{1,0,0,1,0,0,0,1,1,1,0,0,2,0,0,1},1},
                                           {"haddock",{0,0,1,0,0,1,0,1,1,0,0,1,0,1,0,0},4},
                                           {"sealion",{1,0,0,1,0,1,1,1,1,1,0,1,2,1,0,1},1},
                                           {"seasnake",{0,0,0,0,0,1,1,1,1,0,1,0,0,1,0,0},3},
                                           {"seawasp",{0,0,1,0,0,1,1,0,0,0,1,0,0,0,0,0},7},
                                           {"skimmer",{0,1,1,0,1,1,1,0,1,1,0,0,2,1,0,0},2},
                                           {"skua",{0,1,1,0,1,1,1,0,1,1,0,0,2,1,0,0},2},
                                           {"slowworm",{0,0,1,0,0,0,1,1,1,1,0,0,0,1,0,0},3},
                                           {"slug",{0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0},7},
                                           {"sole",{0,0,1,0,0,1,0,1,1,0,0,1,0,1,0,0},4},
                                           {"sparrow",{0,1,1,0,1,0,0,0,1,1,0,0,2,1,0,0},2},
                                           {"squirrel",{1,0,0,1,0,0,0,1,1,1,0,0,2,1,0,0},1}};

  //Loop choices
  while (choice <= 5 && choice >= 1) {
    printf("Here is the menu - enter a number between 1 and 5\n\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    //Choice 1 call function 1
    if (choice == 1) {
      fileRead = readFromFile(argv[1], dataZoo);
    }
    //Choice 2 call function 2
    else if (choice == 2) {
      distanceFunctions (vector1, vector2, &euclideanDistance, &hammingDistance, &jaccardSimilarity);

      //Display results
      printf("\nEuclidean Distance: %f\n", euclideanDistance);
      printf("Hamming Distance: %d\n", hammingDistance);
      printf("Jaccard Similarity: %f\n\n", jaccardSimilarity);
    }
    //Choice 3 call function 3 if function 1 has already been called
    else if (choice == 3 && fileRead == 1) {
      //Find K nearest neighbours using Euclidean distance
      whichDistanceFunction = 1;
      findKNearestNeighbors (dataZoo, vector1, k, whichDistanceFunction, kNearestNeighbors);
      printf("Nearest neighbours for new sample with Euclidean distance: ");
      for (int i=0; i<k; i++) {
        printf("%d ", kNearestNeighbors[i]);
      }

      //Find K nearest neighbours using Hamming distance
      whichDistanceFunction = 2;
      findKNearestNeighbors (dataZoo, vector1, k, whichDistanceFunction, kNearestNeighbors);
      printf("\nNearest neighbours for new sample with Hamming distance: ");
      for (int i=0; i<k; i++) {
        printf("%d ", kNearestNeighbors[i]);
      }

      //Find K nearest neighbours using Jaccard simmilarity
      whichDistanceFunction = 3;
      findKNearestNeighbors (dataZoo, vector1, k, whichDistanceFunction, kNearestNeighbors);
      printf("\nNearest neighbours for new sample with Jaccard Simmilarity: ");
      for (int i=0; i<k; i++) {
        printf("%d ", kNearestNeighbors[i]);
      }

      printf("\n\n");
    }
    //Choice 4 call function 4 if function 1 has already been called
    else if (choice == 4 && fileRead == 1) {
      //Predict class using Eclidean distance
      whichDistanceFunction = 1;
      predictedClass = predictClass(dataZoo, vector1, whichDistanceFunction, k);
      printf("\nThe predicted class is: %d\n", predictedClass);

      //Predict class using Hamming distance
      whichDistanceFunction = 2;
      predictedClass = predictClass(dataZoo, vector1, whichDistanceFunction, k);
      printf("\nThe predicted class is: %d\n", predictedClass);

      //Predict class using Jaccard simmilarity
      whichDistanceFunction = 3;
      predictedClass = predictClass(dataZoo, vector1, whichDistanceFunction, k);
      printf("\nThe predicted class is: %d\n\n", predictedClass);
    }
    //Choice 5 call function 5 if function 1 has already been called
    else if (choice == 5 && fileRead == 1) {
      for (int i=1; i<=3; i++) {
        whichDistanceFunction = i;
        accuracy = findAccuracy (dataZoo, whichDistanceFunction, testData, k);
        printf("The accuracy for the test data is %f\n\n", accuracy);
      }
    }
    //Exit if incorrect choice is entered or file is not read first
    else {
      printf("Error\n");
      choice = 6;
    }
  }
  return 0;
}

