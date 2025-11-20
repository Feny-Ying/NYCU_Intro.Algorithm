#include<cstdlib>
#include <iostream>
#include <vector>

class point
{
public:
	long long int x;
	long long int y;
	point(long long int x, long long int y)
	{
		this->x = x;
		this->y = y;
	}
};

bool vectorcmp(point p1, point p2)
{
	if (p1.x * p2.y - p2.x * p1.y > 0)
	{
		return true;
	}
	else if (p1.x * p2.y - p2.x * p1.y < 0)
	{
		return false;
	}
	else
	{
		if ((p1.x * p1.x + p1.y * p1.y) < (p2.x * p2.x + p2.y * p2.y))
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}


int main()
{
	std::vector<point> points;
	long long int x1, x2, y1, y2;
	std::cin >> x1 >> y1 >> x2 >> y2;
	points.push_back(point(x1, y1));
	points.push_back(point(x2, y2));

	if (vectorcmp(points[0], points[1]))
	{
		std::cout << "true";
	}
	else
	{
		std::cout << "false";
	}


	return 0;
}