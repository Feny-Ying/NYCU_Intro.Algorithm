/*#include<cstdlib>
#include <iostream>
#include <vector>
#include <algorithm>

class point
{
public:
	long long int x;
	long long int y;
	long long int number;
	point(long long int x, long long int y, long long int number)
	{
		this->x = x;
		this->y = y;
		this->number = number;
	}
};

bool vectorcmp(const point& p1, const point& p2, const point& stander)
{
	long long int x1 = p1.x - stander.x;
	long long int y1 = p1.y - stander.y;
	long long int x2 = p2.x - stander.x;
	long long int y2 = p2.y - stander.y;


	if (x1 * y2 - x2 * y1 > 0)
	{
		return true;
	}
	else if (x1 * y2 - x2 * y1 < 0)
	{
		return false;
	}
	else
	{
		if ((x1 * x1 + y1 * y1) < (x2 * x2 + y2 * y2))
		{
			return true;
		}
		else
		{
			return false;
		}
	}

}


long long cross_product(const point& p1, const point& p2, const point& p3) {
	return (p2.x - p1.x) * (p3.y - p1.y) - (p2.y - p1.y) * (p3.x - p1.x);
}

void Graham_scan(std::vector<point> points)
{
	std::vector<point> CH;

	CH.push_back(points[0]);
	CH.push_back(points[1]);

	for (int i = 2; i < points.size(); i++)
	{
		while (CH.size()>1 && cross_product(CH[CH.size()-2], CH.back(), points[i])<=0)
		{
			CH.pop_back();
		}
		CH.push_back(points[i]);
	}
	std::cout << CH.size() + 1 << std::endl;


	for (int i = 0; i < CH.size(); i++)
	{
		std::cout <<  CH[i].number<<" ";
	}
	std::cout <<  CH[0].number;

}

int main()
{

	std::vector<point> points;
	long long int n, j = 1;
	long long int x, y;
	std::cin >> n;
	while (n--)
	{
		std::cin >> x >> y;
		points.push_back(point(x, y, j));
		j++;
	}

	std::swap(points[0], *std::min_element(points.begin(), points.end(), [](const point& p1, const point& p2) {
		return p1.x < p2.x || (p1.x == p2.x && p1.y < p2.y);
		}));

	sort(points.begin() + 1, points.end(), [&](const point& p1, const point& p2) {
		return vectorcmp(p1, p2, points[0]);
		});

	Graham_scan(points);

	return 0;
}
*/

#include<iostream>
#include<vector>
#include <algorithm>

using namespace std;

class point{
public:
	long long x,y;
	int index;

	point(long long x,long long y,int index)
	{
	this->x=x;
	this->y=y;
	this->index=index;
	}

};

int cmp(const point& p1,const point& p2,const point& stder)
{
	long long x1=p1.x-stder.x;
	long long x2=p2.x-stder.x;
	long long y1=p1.y-stder.y;
	long long y2=p2.y-stder.y;

	if(x1*y2-x2*y1 > 0) return 1;
	if(x1*y2-x2*y1 < 0) return 0;

	if(x1*y2-x2*y1 == 0)
	{
		if(x2*x2+y2*y2 - x1*x1-y1*y1 >0){ 
			return 1;
		}else{
			return 0;
		}
	}
}


long long crossproduct(const point& p1,const point& p2,const point& p3){
	return (p2.x-p1.x)*(p3.y-p1.y)-(p3.x-p1.x)*(p2.y-p1.y);
}

void Graham_scan(vector<point> points)
{
	vector<point> CH;

	CH.push_back(points[0]);
	CH.push_back(points[1]);

	for(int i=2;i<points.size();i++)
	{
		
		while(CH.size()>1 && crossproduct(CH[CH.size()-2],CH.back(),points[i])<=0)
		{
			CH.pop_back();
		}
		CH.push_back(points[i]);

	}

	cout<<CH.size()+1 << endl;

	for(int i=0;i<CH.size();i++)
	{
		cout << CH[i].index << " ";
	}

	cout << CH[0].index << endl;

}


int main()
{
	vector<point> points;
	long long x,y;
	int index=1;
	int n;
	cin>>n;
	while(n--)
	{
		cin>>x>>y;
		points.push_back(point(x, y, index));
		index++;
	}

	swap(points[0], *min_element(points.begin(), points.end(), [](const point& p1, const point& p2) {
		return p1.x < p2.x || (p1.x == p2.x && p1.y < p2.y);
		}));

	sort(points.begin() + 1, points.end(), [&](const point& p1, const point& p2) {
		return cmp(p1, p2, points[0]);
		});

	Graham_scan(points);

	return 0;
}
