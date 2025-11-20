#include<stdio.h>
#include<stdlib.h>
#include <iostream>
#include<vector>
#include <algorithm>


using namespace std;

class Student
{
public:
	int Chinese=0, English=0, Mathematics=0, Science=0, Social_Studies=0,number=0;
	Student(int Ch,int Eg, int Math, int Sc,int SS,int num)
	{
		Chinese= Ch;
		English = Eg;
		Mathematics = Math;
		Science= Sc;
		Social_Studies=SS;
		number = num;
	}

};



void Swap(Student& p, Student& q)
{
	Student temp = p;
	p = q;
	q = temp;
}

int Min(Student A)
{
	return min({ A.Chinese, A.English, A.Mathematics, A.Science, A.Social_Studies });
}

int total(Student A)
{
	return  A.Chinese + A.English + A.Mathematics + A.Science + A.Social_Studies;
}

void bubble_sort(vector<Student> &a, int n) {
	for (int i = 0; i < n - 1; i++)
	{
		for (int j = 0; j < n - 1 - i; j++)
		{
			if (Min(a[j])<90 &&  Min(a[j + 1])>=90)
			{
				
				Swap(a[j], a[j + 1]);
				continue;
			}
			if ((Min(a[j]) < 90 && Min(a[j + 1]) < 90) || (Min(a[j]) >= 90 && Min(a[j + 1]) >= 90))
				{
					if(total(a[j])<total(a[j+1]))
					{
						Swap(a[j], a[j + 1]);
						continue;
					}
					else if(total(a[j]) == total(a[j + 1]))
			{
				if (a[j].Chinese <= a[j + 1].Chinese)
				{
					if (a[j].Chinese == a[j + 1].Chinese)
					{
						if (a[j].English <= a[j + 1].English)
						{
							if (a[j].English == a[j + 1].English)
							{
								if (a[j].Mathematics <= a[j + 1].Mathematics)
								{
									if (a[j].Mathematics == a[j + 1].Mathematics)
									{
										if (a[j].Science <= a[j + 1].Science)
										{
											if (a[j].Science == a[j + 1].Science)
											{
												if (a[j].Social_Studies < a[j + 1].Social_Studies)
												{
													Swap(a[j], a[j + 1]);
												}
												continue;
											}
											Swap(a[j], a[j + 1]);
											continue;
										}
									}
									Swap(a[j], a[j + 1]);
									continue;
								}
							}
							Swap(a[j], a[j + 1]);
							continue;
						}
					}
					Swap(a[j], a[j + 1]);
					continue;
				}
				

			}
					else
					{
						continue;
					}
					
				}

			
		}
		
	}

}

bool isExceptionalPerformance(Student& a) 
{
	return a.Chinese >= 90 && a.English >= 90 && a.Mathematics >= 90 &&
		a.Science >= 90 && a.Social_Studies >= 90;
}


int partition(vector<Student>& a, int low, int high) {
	Student pivot = a[high]; 
	int i = low - 1;

	for (int j = low; j < high; j++) {
		bool exceptionalA = isExceptionalPerformance(a[j]);
		bool exceptionalB = isExceptionalPerformance(pivot);

		// Step 1
		if (exceptionalA && !exceptionalB) {
			i++;
			swap(a[i], a[j]);
		}
		else if (!exceptionalA && exceptionalB) {
			continue;
		}
		else {
			// Step 2
			int totalA = total(a[j]);
			int totalB = total(pivot);

			if (totalA > totalB) {
				i++;
				swap(a[i], a[j]);
			}
			else if (totalA == totalB) {
				// Step 3
				if (a[j].Chinese > pivot.Chinese) {
					i++;
					swap(a[i], a[j]);
				}
				else if (a[j].Chinese == pivot.Chinese && a[j].English > pivot.English) {
					i++;
					swap(a[i], a[j]);
				}
				else if (a[j].Chinese == pivot.Chinese && a[j].English == pivot.English && a[j].Mathematics > pivot.Mathematics) {
					i++;
					swap(a[i], a[j]);
				}
				else if (a[j].Chinese == pivot.Chinese && a[j].English == pivot.English && a[j].Mathematics == pivot.Mathematics && a[j].Science > pivot.Science) {
					i++;
					swap(a[i], a[j]);
				}
				else if (a[j].Chinese == pivot.Chinese && a[j].English == pivot.English && a[j].Mathematics == pivot.Mathematics && a[j].Science == pivot.Science && a[j].Social_Studies > pivot.Social_Studies) {
					i++;
					swap(a[i], a[j]);
				}
			}
		}
	}
	
	swap(a[i + 1], a[high]);
	return i + 1;
}


void quick_sort(vector<Student>& a, int low, int high) {
	if (low < high) {
		int pi = partition(a, low, high);
		quick_sort(a, low, pi - 1);
		quick_sort(a, pi + 1, high);
	}
}




int main()
{
	vector<Student>  students;
	vector<int> rank;
	int n,i=1;
	cin>> n;
	while (n--)
	{
		int Ch, Eg, Math, Sc, SS;
		cin>> Ch >> Eg >> Math >> Sc >> SS;
		students.push_back(Student(Ch, Eg, Math, Sc, SS,i));
		rank.push_back(i);
		i++;
	}
	
	//bubble_sort(students, students.size());
	quick_sort(students, 0, students.size() - 1);

	vector<int> ranks(students.size());
	for (int rank = 0,j=1; rank < students.size(); ++rank,j++) {
		ranks[students[rank].number - 1] =  j;
	}


	cout << ranks[0];
	for (int i = 1; i<students.size(); i++) {
		cout <<" "<< ranks[i];
	}

}