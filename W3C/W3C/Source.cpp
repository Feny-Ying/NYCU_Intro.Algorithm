#include<cstdlib>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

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

/*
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

}*/
long long cross_product(const point& p1, const point& p2, const point& p3) {
	return (p2.x - p1.x) * (p3.y - p1.y) - (p2.y - p1.y) * (p3.x - p1.x);
}

bool polar_order(const point& p0, const point& p1, const point& p2) {
	long long cp = cross_product(p0, p1, p2);
	if (cp == 0) {

		return (p1.x - p0.x) * (p1.x - p0.x) + (p1.y - p0.y) * (p1.y - p0.y) <
			(p2.x - p0.x) * (p2.x - p0.x) + (p2.y - p0.y) * (p2.y - p0.y);
	}
	return cp > 0;
}

vector<point> Graham_scan(vector<point> points)
{
	vector<point> CH;

	CH.push_back(points[0]);
	CH.push_back(points[1]);

	for (int i = 2; i < points.size(); i++)
	{
		while (CH.size() > 1 && cross_product(CH[CH.size() - 2], CH.back(), points[i]) <= 0)
		{
			CH.pop_back();
		}
		CH.push_back(points[i]);
	}


	return CH;
}


int binary_search_convex(vector<point>& hull, point& query, int left, int right) {

	while (left < right) {
		int mid = left + (right - left) / 2;


		if (cross_product(query, hull[mid], hull[mid + 1]) >= 0) {
			left = mid + 1;
		}
		else {
			right = mid;
		}
	}
	return left;
}



int main()
{

	vector<point> points;
	long long int n,m, j = 1;
	long long int x, y;
	cin >> n>>m;
	while (n--)
	{
		cin >> x >> y;
		points.push_back(point(x, y, j));
		j++;
	}

	swap(points[0], *min_element(points.begin(), points.end(), [](const point& p1, const point& p2) {
		return p1.y < p2.y || (p1.y == p2.y && p1.x < p2.x);
		}));
	/*
	sort(points.begin() + 1, points.end(), [&](const point& p1, const point& p2) {
		return vectorcmp(p1, p2, points[0]);
		});*/

	sort(points.begin()+1, points.end(), [&](const point& p1, const point& p2) {
		return polar_order(points[0], p1, p2);
		});

	vector<point> CH;
	CH =Graham_scan(points);

	vector<point> query;

	while (m--)
	{
		cin >> x >> y;
		query.push_back(point(x, y, 0));
	}
	/*
	for(int k=0 ; k< query.size() ; k++)
	{
		int o = CH.size()-1;
		while (o >0 && (cross_product(CH[o], CH[o-1], query[k]) >0))
		{
			o--;
		}

		cout << CH[o].number << endl;
	}*/
	for (point& q : query)
	{
		int index = binary_search_convex(CH, q, 1, CH.size() - 1);

		cout << CH[index].number << endl;
	}


	return 0;
}