#include "givenA1.h"

/* Task 1 */
int readFromFile (char fName [30], struct Animal dataZoo [NUM_SAMPLES]) {
  FILE * file;
  int count = 0;

  file = fopen (fName, "r");

  if (file == NULL) {
    //No file found
    fclose(file);
    return -1;
  }
  else {
    printf("\n");
    while (!feof (file) && count < NUM_SAMPLES) {
      //Read animal's name
      fscanf(file, "%s", dataZoo[count].animalName);
      printf("%s ", dataZoo[count].animalName);

      //Read all the animal's features
      for (int i=0; i<NUM_FEATURES; i++) {
        fscanf(file, "%d", &dataZoo[count].features[i]);
        printf("%d ", dataZoo[count].features[i]);
      }

      //Read animal's class
      fscanf(file, "%d", &dataZoo[count].classLabel);
      printf("%d\n", dataZoo[count].classLabel);

      count++;
    }

    fclose (file);
    return 1;
  }
}

/* Task 2 */
void distanceFunctions (int vector1 [NUM_FEATURES],
                        int vector2 [NUM_FEATURES],
                        float * euclideanDistance,
                        int * hammingDistance,
                        float * jaccardSimilarity) {
  *euclideanDistance = 0;
  *hammingDistance = 0;
  *jaccardSimilarity = 0;
  float num1Matches = 0;
  float num0Matches = 0;

  //Euclidean Distance
  for (int i=0; i<NUM_FEATURES; i++) {
    //Summation
    *euclideanDistance += (vector1[i]-vector2[i])*(vector1[i]-vector2[i]);
  }
  *euclideanDistance = (float) sqrtf(*euclideanDistance);

  //Hamming Distance
  for (int j=0; j<NUM_FEATURES; j++) {
    //Count number of different elements
    if (vector1[j] != vector2[j]) {
      *hammingDistance = *hammingDistance+1;
    }
  }

  //Jaccard Similarity
  for (int k=0; k<NUM_FEATURES; k++) {
    //Count number of matching 1s
    if (vector1[k] == 1 && vector2[k] == 1) {
      num1Matches ++;
    }

    //Count number of matching 0s
    if (vector1[k] == 0 && vector2[k] == 0) {
      num0Matches ++;
    }
  }
  //Calulate Jaccard Similarity using formula
  *jaccardSimilarity = num1Matches/(NUM_FEATURES-num0Matches);
}

/* Task 3 */
void findKNearestNeighbors (struct Animal dataZoo [NUM_SAMPLES], int newSample [NUM_FEATURES], int k, int whichDistanceFunction, int kNearestNeighbors [NUM_SAMPLES]) {
  float euclideanDistance, jaccardSimilarity;
  int hammingDistance;
  float distances[NUM_SAMPLES];
  int indicies[NUM_SAMPLES];

  //Fill indicies list
  for (int x=0; x<NUM_SAMPLES; x++) {
    indicies[x] = x;
  }

  //Calculate Distances
  for (int i=0; i<NUM_SAMPLES; i++) {
    distanceFunctions (newSample, dataZoo[i].features, &euclideanDistance, &hammingDistance, &jaccardSimilarity);
    //Save correct distance value from chosen distance function
    if (whichDistanceFunction == 1) {
      distances[i] = euclideanDistance;
    }
    else if (whichDistanceFunction == 2) {
      distances[i] = hammingDistance;
    }
    else {
      distances[i] = jaccardSimilarity;
    }
  }

  //Sorting distances from smallest to largest
  //https://www.geeksforgeeks.org/insertion-sort-algorithm/
  int j;
  //for every distance value in the array
  for (int h=1; h<NUM_SAMPLES; h++) {
    j = h;
    //If distance function is Euclidean distance or Hamming distance
    if (whichDistanceFunction == 1 || whichDistanceFunction == 2) {
    //Swap the current distance and index with value to the left until it is the next smallest value 
      while(j>0 && distances[j-1] > distances[j]) {
        int temp1 = indicies[j];
        float temp2 = distances[j];
        indicies[j] = indicies[j-1];
        distances[j] = distances[j-1];
        indicies[j-1] = temp1;
        distances[j-1] = temp2;

        j--;
      }
    }
    //If distance function is Jaccard Similarity
    else {
      while(j>0 && distances[j-1] < distances[j]) {
        int temp1 = indicies[j];
        float temp2 = distances[j];
        indicies[j] = indicies[j-1];
        distances[j] = distances[j-1];
        indicies[j-1] = temp1;
        distances[j-1] = temp2;

        j--;
      }
    }
  }

  //Save indicies
  for (int n=0; n<k; n++) {
    kNearestNeighbors[n] = indicies[n];
  }

  //Sorting indices in accending or decending order
  for (int h=1; h<k; h++) {
    j = h;
    //If distance function is Euclidean distance or Hamming distance
    if (whichDistanceFunction == 1 || whichDistanceFunction == 2) {
      //Swap current index with index to the left until it is next smallest
      while(j>0 && kNearestNeighbors[j-1] < kNearestNeighbors[j]) {
        int temp = kNearestNeighbors[j];
        kNearestNeighbors[j] = kNearestNeighbors[j-1];
        kNearestNeighbors[j-1] = temp;

        j--;
      }
    }
    //If distance function is Jaccard Similarity
    else {
      //Swap current index with index to the left until it is next largest
      while(j>0 && kNearestNeighbors[j-1] > kNearestNeighbors[j]) {
        int temp = kNearestNeighbors[j];
        kNearestNeighbors[j] = kNearestNeighbors[j-1];
        kNearestNeighbors[j-1] = temp;

        j--;
      }
    }
  }
}

/* Task 4 */
int predictClass (struct Animal dataZoo [NUM_SAMPLES], int newSample [NUM_FEATURES], int whichDistanceFunction, int k) {
  int kNearestNeighbors[NUM_SAMPLES];
  int count, predictedClass;
  int highestCount = 0;

  //Find and save the K nearest neighbours
  findKNearestNeighbors(dataZoo, newSample, k, whichDistanceFunction, kNearestNeighbors);

  //For every class
  for (int i=1; i<=NUM_CLASSES; i++) {
    count = 0;
    //Count how many times the current class appears
    for (int j=0; j<k; j++) {
      if (dataZoo[kNearestNeighbors[j]].classLabel == i) {
        count ++;
      }
    }
    //If the current class appears more than the previous highest appearing class replace it
    if (count > highestCount) {
      highestCount = count;
      predictedClass = i;
    }
  }

  return predictedClass;
}

/* Task 5 */
float findAccuracy (struct Animal dataZoo [NUM_SAMPLES], int whichDistanceFunction, struct Animal testData [NUM_TEST_DATA], int k) {
  float correctPredictions, accuracy;
  int prediction;

  //For all test data
  for (int i=0; i<NUM_TEST_DATA; i++) {
    //Predict the animal's class
    prediction = predictClass(dataZoo, testData[i].features, whichDistanceFunction, k);
    printf("%d ",prediction);

    //Check if prediction is correct
    if (prediction == testData[i].classLabel) {
      //Count correct predicctions
      correctPredictions ++;
    }
  }

  //Calculate accuracy of predictions
  printf("\n%g\n%d\n", correctPredictions, NUM_TEST_DATA);
  accuracy = correctPredictions/NUM_TEST_DATA;

  return accuracy;
}
