class Point {
public:
	int x;
	int y;
	int sum();
};
int Point::sum() { return x + y; }
int main() { Point p; p.x = 3; p.y = 4; return p.sum(); }

