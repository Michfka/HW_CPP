#include <iostream>

class Point 
{
private:
	int x;
	int y;
public:
	Point(int x = 0, int y = 0) :
		x{ x },
		y{ y }
	{
	}

	int getX() { return x; }
	int getY() { return y; }

	void set(int x = 0, int y = 0) 
	{
		this->x = x;
		this->y = y;
	}

	void render()
	{
		std::cout << "(" << this->x << ";" << this->y << ")\n";
	}
};

class Unit 
{
private:
	short id;
	std::string name;
	Point position;
public:
	Unit(short id, const std::string& name, int x, int y):
		id{ id },
		name{ name },
		position{ x, y }
	{ }

	void show()
	{
		std::cout << "id: " << this->id << " name: " << this->name << '\n';
		this->position.render();
		std::cout << '\n\n';
	}
};

class Thing {
private:
	short id;
	std::string name;
	Point position;
public:
	Thing(short id, const std::string& name, int x, int y) :
		id{ id },
		name{ name },
		position{x, y}
	{}

	Point& getPos() { return position; }

	void show()
	{
		std::cout << this->name << " is at ";
		this->position.render();
	}

	void setPosition(int x, int y)
	{
		position.set(x, y);
	}
	
};

class Backpack
{
private:
	static const int maxCapacity = 10;
	Thing* items[maxCapacity];
	int count;
	int capacity;

	int validItem(Thing* item)
	{
		for (int i{ 0 }; i < count; ++i)
		{
			if (items[i] == item)
			{
				return i;
			}
		}
		return -1;
	}
public:
	Backpack(int capacity):
		items{},
		count{0},
		capacity{capacity > maxCapacity ? maxCapacity : capacity}
	{}

	bool isFull()
	{
		return count >= capacity;
	}

	bool addItem(Thing* item)
	{
		if (item == nullptr || isFull()) return false;

		items[count++] = item;
		return true;
	}

	bool removeItem(Thing* item)
	{
		int ind = validItem(item);
		if (ind == -1) return false;

		for (int i = ind; i < count - 1; ++i)
		{
			items[i] = items[i + 1];
		}
		items[--count] = nullptr;
		return true;
	}

	void show()
	{
		std::cout << "Backpack (" << this->count << "/" << this->capacity << "):\n";
		for (int i{ 0 }; i < count; ++i)
		{
			items[i]->show();
		}
	}
};

class Map
{
private:
	static const int maxItems{ 20 };
	Thing* items[maxItems];
	int count;

	int validItem(Thing* item)
	{
		for (int i{ 0 }; i < count; ++i)
		{
			if (items[i] == item) return i;
		}
		return -1;
	}
public:
	Map():
		items{},
		count{0}
	{}
	bool addItem(Thing* item)
	{
		if (count >= maxItems) return false;
		items[count++] = item;
		return true;
	}

	bool removeItem(Thing* item)
	{
		int ind = validItem(item);
		if (ind == -1) return false;

		for (int i{ ind }; i < count - 1; ++i)
		{
			items[i] = items[i + 1];
		}
		items[--count] = nullptr;
		return true;
	}

	Thing* findAt(Point& pos)
	{
		for (int i{ 0 }; i < count; ++i)
		{
			if (items[i]->getPos().getX() == pos.getX() && items[i]->getPos().getY() == pos.getY()) { return items[i]; }
		}
		return nullptr;
	}

};


int main()
{
	Unit knight{ 1, "Knight", 0, 0 };
	Thing sword{ 1, "Sword", 10, 0 };
	Thing shield{ 2, "Shield", 10, 0 };
	Thing potion{ 3, "Potion", 5, 5 };

	Map map;
	map.addItem(&sword);
	map.addItem(&shield);
	map.addItem(&potion);

	Backpack bag{ 2 };

	Point pos{ 10, 0 };
	Thing* found = map.findAt(pos);
	if (found != nullptr && bag.addItem(found))
	{
		map.removeItem(found);
	}
	bag.show();

	Thing* second = map.findAt(pos);
	if (second != nullptr && !bag.addItem(second))
	{
		std::cout << "Backpack is full\n";
	}

	if (bag.removeItem(&sword))
	{
		sword.setPosition(2, 3);
		map.addItem(&sword);
	}
	sword.show();

	if (!bag.removeItem(&potion))
	{
		std::cout << "Potion is not in backpack\n";
	}

	Backpack bigBag{ 50 };
	bigBag.show();

	knight.show();
	return 0;
}