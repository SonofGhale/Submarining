#include <iostream>
#include <cstring>
#include <vector>
#include <cstdlib>
#include <string>
using namespace std;

iidsjfiosdjfpods

class Object
{
private:
	int Status;
	int Value;
	int Rarity;
public:
	int row;
	int col;
	string Name;

	Object()
	{
		Status = -1;
		Value = 0;
		Rarity = -1;
		Name = "Null Object";
		row = -1;
		col = -1;
	}

	Object(int s, int v, int r, string n)
	{
		if (s < -1)
			Status = -1;
		else if (s > 1)
			Status = 1;
		else
			Status = s;
		
		if (v < 0)
			Value = 0;
		else if (r < 0)
			Value = v;
		else
			Value = v * (r + 1);
		
		if (r < -1)
			Rarity = -1;
		else if (Status == -1)
			Rarity = 0;
		else if (Rarity > 5)
			Rarity = 5;
		else
			Rarity = r;

		Name = n;

		row = -1;
		col = -1;
	}

	Object(int s, int v, int r, string n, int c, int w)
	{
		if (s < -1)
			Status = -1;
		else if (s > 1)
			Status = 1;
		else
			Status = s;

		if (v < 0)
			Value = 0;
		else if (r < 0)
			Value = v;
		else
			Value = v * (r + 1);

		if (r < -1)
			Rarity = -1;
		else if (Status == -1)
			Rarity = 0;
		else if (Rarity > 5)
			Rarity = 5;
		else
			Rarity = r;

		Name = n;

		col = c;
		row = w;
	}

	int getStat()
	{
		return Status;
	}

	int getVal()
	{
		return Value;
	}

	string getRar()
	{
		if (Rarity == 0)
			return "Mundane";
		else if (Rarity == 1)
			return "Common";
		else if (Rarity == 2)
			return "Uncommon";
		else if (Rarity == 3)
			return "Rare";
		else if (Rarity == 4)
			return "Very Rare";
		else if (Rarity == 5)
			return "Ultra Rare";
		else
			return "(Object Reference)";
	}

	string getName()
	{
		return Name;
	}

	/* IMPORTANT.
	* By Default, these values are not to be changed once made, aside from
	* row/col/Rarity, as those are to be used only when an object is found, set
	* only then. If upgrades are to be implemented later for the Submarine,
	* then this class would need to interact with the other class's functions
	* at that point.
	*/

	//Write here if more methods are to be created.

};

class Location
{
public:
	int y;
	int x;

	Location()
	{
		y = 0;
		x = 0;
	}

	Location(int row, int col)
	{
		y = row;
		x = col;
	}

	int getRow()
	{
		return y;
	}

	int getCol()
	{
		return x;
	}
};

class Gameboard
{
private:
	bool endGame = false;
	string endConf;
public:
	int Dives;
	int Funds;
	int Air;
	Object Items[10]; //modified only when used
	vector<vector<char>> Board1;
	vector<vector<char>> Board2;
	vector<vector<char>> Board3;
	vector<vector<char>> Board4;
	vector<vector<char>> Board; //This is the main Board; the one played on. The above variants are a copy of each map for the purpose of keeping track of Map conditions/changes.
	Object objects[20];
	Location Locations1[8];
	Location Locations2[8];
	Location Locations3[8];
	Location Locations4[8];
	Object Temp[20]; //modified only when used
	char prevTile;
	int prevX;
	int prevY;
	int subY;
	int subX;
	string mov;
	string null;
	int thisBoard = 0;

	Gameboard(size_t rows = 30, size_t cols = 15, char placeholder = '.')
		: Board(rows, std::vector<char>(cols, placeholder)),
		Board1(rows, std::vector<char>(cols, placeholder)),
		Board2(rows, std::vector<char>(cols, placeholder)),
		Board3(rows, std::vector<char>(cols, placeholder)),
		Board4(rows, std::vector<char>(cols, placeholder))
		//Assigning placeholders to instantiate the 2d Vectors before modifying to allow for said modification.
	{
		Funds = 0;
		Air = 400;
		prevTile = '~';
		subY = 2;
		subX = 7;
		thisBoard = 1;

		//Setting all Boards's Initial Tiles

		//Map 1 Layout (Surface)
		Board1[0] = { 'X', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'X' };
		Board1[1] = { 'X', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', 'X' };
		Board1[2] = { 'X', '~', '~', '~', '~', '~', '~', '@', '~', '~', '~', '~', '~', '~', 'X' };
		Board1[3] = { 'X', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'X' };
		Board1[4] = { 'X', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'X' };
		Board1[5] = { 'X', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'X' };
		Board1[6] = { 'X', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board1[7] = { 'X', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board1[8] = { 'X', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '*', '#', 'X' };
		Board1[9] = { 'X', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', 'X' };
		Board1[10] = { 'X', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', 'X' };
		Board1[11] = { 'X', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', '#', '#', 'X' };
		Board1[12] = { 'X', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', '#', 'X' };
		Board1[13] = { 'X', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', '#', 'X' };
		Board1[14] = { 'X', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', 'X' };
		Board1[15] = { 'X', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board1[16] = { 'X', '#', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '=' };
		Board1[17] = { 'X', '#', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', '=' };
		Board1[18] = { 'X', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', '#', '#', 'X' };
		Board1[19] = { 'X', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '*', '#', '#', '#', '#', 'X' };
		Board1[20] = { 'X', '#', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', 'X' };
		Board1[21] = { 'X', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', 'X' };
		Board1[22] = { 'X', '#', '#', '#', '*', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board1[23] = { 'X', '#', '#', '#', '#', '#', ' ', ' ', '#', '#', '#', ' ', ' ', '#', 'X' };
		Board1[24] = { 'X', '#', 'O', '#', '#', ' ', ' ', '#', '#', '#', '#', ' ', ' ', ' ', '=' };
		Board1[25] = { 'X', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', ' ', '#', '#', ' ', ' ', '=' };
		Board1[26] = { '=', ' ', ' ', ' ', ' ', ' ', '#', '#', ' ', ' ', ' ', '#', '#', '#', 'X' };
		Board1[27] = { '=', ' ', ' ', '#', '#', '#', '#', '#', ' ', ' ', ' ', '#', '#', '#', 'X' };
		Board1[28] = { 'X', '#', '#', '#', '#', '#', '#', '#', ' ', ' ', '#', '#', '#', '#', 'X' };
		Board1[29] = { 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', '=', '=', 'X', 'X', 'X', 'X', 'X' };

		//Map 2 Layout (Left of Surface)
		Board2[0] = { 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X' };
		Board2[1] = { 'X', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', 'X' };
		Board2[2] = { 'X', '#', ' ', ' ', ' ', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board2[3] = { 'X', '#', ' ', ' ', ' ', '#', '#', '#', ' ', ' ', ' ', ' ', '#', '#', 'X' };
		Board2[4] = { 'X', '#', ' ', ' ', ' ', ' ', '#', '#', '#', '#', ' ', ' ', ' ', '#', 'X' };
		Board2[5] = { 'X', '#', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', '#', ' ', ' ', '#', 'X' };
		Board2[6] = { 'X', '#', '*', ' ', '#', ' ', ' ', ' ', '#', '#', '#', ' ', ' ', '#', 'X' };
		Board2[7] = { 'X', '#', '#', '#', '#', '#', ' ', ' ', '#', '#', '#', ' ', ' ', '#', 'X' };
		Board2[8] = { 'X', '#', '#', '#', '#', '#', ' ', ' ', '#', '#', '#', ' ', '#', '#', 'X' };
		Board2[9] = { 'X', '#', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '?', '#', '#', 'X' };
		Board2[10] = { 'X', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', 'X' };
		Board2[11] = { 'X', '#', '#', ' ', ' ', ' ', ' ', '#', '#', ' ', ' ', ' ', ' ', '#', 'X' };
		Board2[12] = { 'X', '#', '#', ' ', ' ', ' ', '#', '#', '#', '#', ' ', ' ', ' ', '#', 'X' };
		Board2[13] = { 'X', '#', '#', '?', '?', '?', '#', '#', '#', '#', '#', ' ', ' ', ' ', 'X' };
		Board2[14] = { 'X', '#', '#', ' ', ' ', ' ', '#', '#', '#', '#', '#', ' ', ' ', ' ', '=' };
		Board2[15] = { 'X', '#', '#', ' ', ' ', ' ', ' ', '#', '#', '#', '#', '#', ' ', ' ', '=' };
		Board2[16] = { 'X', '#', '#', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', '#', '#', '#', 'X' };
		Board2[17] = { 'X', '#', '#', ' ', ' ', '*', '#', '#', '#', '#', '#', '#', '#', '#', 'X' };
		Board2[18] = { 'X', '#', ' ', ' ', ' ', '#', '#', ' ', ' ', '#', '#', '#', '#', '#', 'X' };
		Board2[19] = { 'X', '#', '#', ' ', ' ', ' ', '#', ' ', ' ', '?', ' ', ' ', ' ', '#', 'X' };
		Board2[20] = { 'X', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '?', ' ', ' ', ' ', ' ', '=' };
		Board2[21] = { 'X', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', ' ', ' ', '=' };
		Board2[22] = { 'X', '#', '#', '#', ' ', ' ', ' ', '#', '#', '#', '#', '#', '#', '#', 'X' };
		Board2[23] = { 'X', '#', 'O', '#', ' ', ' ', '#', '#', ' ', ' ', '#', '#', '#', '#', 'X' };
		Board2[24] = { 'X', '#', ' ', '#', '#', ' ', ' ', '#', '#', ' ', ' ', '#', '#', '#', 'X' };
		Board2[25] = { 'X', '#', ' ', ' ', '#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#', 'X' };
		Board2[26] = { 'X', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board2[27] = { 'X', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', ' ', '#', 'X' };
		Board2[28] = { 'X', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', 'X' };
		Board2[29] = { 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X' };

		//Map 3 Layout (Right of Surface)
		Board3[0] = { 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X' };
		Board3[1] = { 'X', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', 'X' };
		Board3[2] = { 'X', '#', '#', '#', '#', '#', '#', '#', '#', '#', 'O', 'O', '#', '#', 'X' };
		Board3[3] = { 'X', '#', '#', '#', '#', '#', '#', '#', '#', '#', ' ', ' ', ' ', '#', 'X' };
		Board3[4] = { 'X', '#', '#', ' ', ' ', ' ', ' ', '#', '#', '#', ' ', ' ', ' ', '#', 'X' };
		Board3[5] = { '=', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '?', ' ', ' ', ' ', 'X' };
		Board3[6] = { '=', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', ' ', '?', ' ', '#', 'X' };
		Board3[7] = { 'X', '#', '#', '#', '*', '#', '#', ' ', ' ', ' ', ' ', ' ', '#', '#', 'X' };
		Board3[8] = { 'X', '#', '#', '#', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', '#', '#', 'X' };
		Board3[9] = { 'X', '#', '#', '#', '#', '#', ' ', ' ', ' ', '#', ' ', ' ', '#', '#', 'X' };
		Board3[10] = { 'X', '#', '#', '#', '#', '#', ' ', ' ', '#', '#', ' ', ' ', '#', '#', 'X' };
		Board3[11] = { 'X', '#', '#', '#', '#', ' ', ' ', ' ', '#', '#', ' ', ' ', ' ', '#', 'X' };
		Board3[12] = { 'X', '#', '#', '#', '#', ' ', ' ', '#', '#', '#', ' ', ' ', ' ', '#', 'X' };
		Board3[13] = { '=', ' ', ' ', '#', '#', ' ', ' ', '#', '#', '#', ' ', ' ', '#', '#', 'X' };
		Board3[14] = { '=', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', ' ', ' ', '#', '#', 'X' };
		Board3[15] = { 'X', '#', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', ' ', ' ', ' ', '#', 'X' };
		Board3[16] = { 'X', '#', '#', ' ', ' ', ' ', ' ', '#', '#', '#', ' ', ' ', ' ', '#', 'X' };
		Board3[17] = { 'X', '#', '#', '#', ' ', ' ', ' ', ' ', '#', '#', ' ', ' ', ' ', '#', 'X' };
		Board3[18] = { 'X', '#', '#', '#', '?', '#', '#', '#', '#', '#', ' ', ' ', ' ', '#', 'X' };
		Board3[19] = { 'X', '#', '#', ' ', ' ', '#', '#', '#', '#', ' ', ' ', ' ', ' ', '#', 'X' };
		Board3[20] = { 'X', '#', ' ', ' ', ' ', '#', '#', 'O', '#', ' ', ' ', ' ', ' ', '#', 'X' };
		Board3[21] = { 'X', '#', ' ', ' ', ' ', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board3[22] = { 'X', '#', ' ', ' ', ' ', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board3[23] = { 'X', '#', '#', '#', '#', '#', '#', ' ', ' ', ' ', '#', ' ', ' ', '#', 'X' };
		Board3[24] = { 'X', '#', '#', '#', '#', '#', '#', ' ', ' ', '#', '#', ' ', ' ', '#', 'X' };
		Board3[25] = { '=', ' ', ' ', ' ', ' ', ' ', '?', ' ', ' ', '#', '#', ' ', ' ', '#', 'X' };
		Board3[26] = { '=', ' ', ' ', ' ', ' ', ' ', '?', ' ', ' ', '#', '#', ' ', ' ', '#', 'X' };
		Board3[27] = { '=', ' ', ' ', ' ', ' ', '#', '#', '#', '#', '#', '#', '*', '#', '#', 'X' };
		Board3[28] = { 'X', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', 'X' };
		Board3[29] = { 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X' };
		
		//Map 4 Layout (Hidden Area - Opened by Destroying Terrain only)
		Board4[0] = { 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', '=', '=', 'X', 'X', 'X', 'X', 'X' };
		Board4[1] = { 'X', '#', '#', '#', '#', '#', '#', '#', '?', '?', '#', '#', '#', '#', 'X' };
		Board4[2] = { 'X', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', 'X' };
		Board4[3] = { '=', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board4[4] = { '=', ' ', ' ', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board4[5] = { 'X', '#', '#', '#', '#', '#', '#', '?', '#', '#', ' ', ' ', '*', '#', 'X' };
		Board4[6] = { 'X', '#', '#', 'O', '#', '#', ' ', ' ', ' ', '#', '#', ' ', '#', '#', 'X' };
		Board4[7] = { 'X', '#', ' ', ' ', '#', '#', ' ', ' ', ' ', '#', '#', '#', '#', '#', 'X' };
		Board4[8] = { 'X', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '=' };
		Board4[9] = { 'X', '#', ' ', ' ', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '=' };
		Board4[10] = { 'X', '#', '#', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '=' };
		Board4[11] = { 'X', '#', ' ', '?', ' ', '#', ' ', ' ', ' ', '#', '#', '#', '#', '#', 'X' };
		Board4[12] = { 'X', '#', ' ', '?', '?', '#', '*', ' ', ' ', '?', ' ', ' ', ' ', '#', 'X' };
		Board4[13] = { 'X', '#', ' ', ' ', '#', '#', ' ', ' ', ' ', '#', '#', ' ', ' ', '#', 'X' };
		Board4[14] = { 'X', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', '#', 'X' };
		Board4[15] = { 'X', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', '#', 'X' };
		Board4[16] = { 'X', '#', ' ', ' ', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', 'X' };
		Board4[17] = { 'X', '#', '#', '#', '#', ' ', ' ', ' ', '#', '?', '?', '?', '#', '#', 'X' };
		Board4[18] = { 'X', '#', '#', '#', ' ', '?', ' ', '#', '#', ' ', ' ', ' ', '#', '#', 'X' };
		Board4[19] = { 'X', '#', '#', ' ', ' ', ' ', '#', '#', '#', '?', '?', '?', '#', '#', 'X' };
		Board4[20] = { 'X', '#', '#', ' ', ' ', '#', '#', '#', ' ', ' ', ' ', ' ', '#', '#', 'X' };
		Board4[21] = { 'X', '#', '#', ' ', ' ', '#', '#', '#', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board4[22] = { 'X', '#', '#', ' ', ' ', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board4[23] = { 'X', '#', '#', ' ', ' ', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board4[24] = { 'X', '#', '#', ' ', ' ', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board4[25] = { 'X', '#', ' ', ' ', ' ', ' ', '#', '#', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board4[26] = { 'X', '#', ' ', ' ', ' ', ' ', '#', '#', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board4[27] = { 'X', '#', ' ', ' ', ' ', ' ', '#', '#', ' ', ' ', ' ', ' ', ' ', '#', 'X' };
		Board4[28] = { 'X', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', 'X' };
		Board4[29] = { 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X' };


		/*Randomly determine Object locations after the first dive, and also
		* randomize the number of Objects with a minimum of 1, maximum of 15.
		* This will be handled by the check that triggers when reaching the Surface.
		* This check in and of itself compares if the last tile you were on was a
		* Surface Tile or not, which is updated only with the Move action.
		*/

	
		//Map 1 Loot Locations
		Locations1[0] = Location(8, 12);
		Locations1[1] = Location(12, 2);
		Locations1[2] = Location(19, 3);
		Locations1[3] = Location(19, 9);
		Locations1[4] = Location(22, 4);
		Locations1[5] = Location(22, 9);
		Locations1[6] = Location(25, 6);
		Locations1[7] = Location(27, 10);

		//Map 2 Loot Locations
		Locations2[0] = Location(2, 12);
		Locations2[1] = Location(3, 8);
		Locations2[2] = Location(6, 3);
		Locations2[3] = Location(14, 11);
		Locations2[4] = Location(17, 5);
		Locations2[5] = Location(23, 8);
		Locations2[6] = Location(25, 3);
		Locations2[7] = Location(26, 11);

		//Map 3 Loot Locations
		Locations3[0] = Location(5, 13);
		Locations3[1] = Location(7, 4);
		Locations3[2] = Location(11, 7);
		Locations3[3] = Location(12, 12);
		Locations3[4] = Location(17, 7);
		Locations3[5] = Location(22, 3);
		Locations3[6] = Location(26, 8);
		Locations3[7] = Location(27, 11);

		//Map 4 Loot Locations
		Locations4[0] = Location(5, 12);
		Locations4[1] = Location(8, 2);
		Locations4[2] = Location(11, 4);
		Locations4[3] = Location(12, 6);
		Locations4[4] = Location(13, 12);
		Locations4[5] = Location(23, 7);
		Locations4[6] = Location(26, 5);
		Locations4[7] = Location(27, 11);

		//Set the Object List to pull from when generating Objects
		objects[0] = Object(0, 10, -1, "Gold Coin");
		objects[1] = Object(-1, 5, -1, "Knitted Doll");
		objects[2] = Object(0, 31, -1, "Cobalt Bar");
		objects[3] = Object(0, 24, -1, "Steel Sword");
		objects[4] = Object(-1, 4, -1, "Game Console");
		objects[5] = Object(0, 66, -1, "Shining Gemstone");
		objects[6] = Object(0, 42, -1, "Glowing Scales");
		objects[7] = Object(0, 14, -1, "Metal Pipe");
		objects[8] = Object(-1, 0, -1, "Skeletal Remains");
		objects[9] = Object(0, 84, -1, "Pirate's Bounty Pouch");
		objects[10] = Object(1, 30, -1, "Dynamite");
		objects[11] = Object(1, 30, -1, "Dynamite");
		objects[12] = Object(-1, 4, -1, "Soaked Rations");
		objects[13] = Object(0, 69, -1, "Unidentified Choral Flora");
		objects[14] = Object(0, 53, -1, "Old Rifle");
		objects[15] = Object(0, 17, -1, "Fishing Rod");
		objects[16] = Object(0, 25, -1, "Broken Spyglass");
		objects[17] = Object(-1, 1, -1, "Waterlogged Wood");
		objects[18] = Object(0, 37, -1, "Scrap Metal");
		objects[19] = Object(0, 128, -1, "Treasure Chest");
		
		Board = Board1; //Sets playable Board to the Starting Board
		Board1[2][7] = '~'; //Bug where returning to Map1 would have a second inanimate Sub in start position. Funny, but no.
	}

	int getX()
	{
		return subX;
	}

	int getY()
	{
		return subY;
	}

	char getTile(int x, int y)
	{
		return Board[y][x];
	}

	void Inspect()
	{
		string choice;
		bool found = false;
		bool destruct = false;
		
		for (int y = getY() - 1; y <= (getY() + 1); y++)
		{
			for (int x = getX() - 1; x <= (getX() + 1); x++)
			{
				if ((Board[y][x] == '?') && (destruct != true))
				{
					cout << "There is some weak Terrain nearby, maybe you can break through it somehow?" << endl;
					destruct = true;
				}
				
				if ((Board[y][x] == '*') || ((Board[y][x] == Board[subY][subX]) && (prevTile == '*')))
				{
					cout << "Item Located!" << endl;
					int rando = (rand() % 20);
					int rar = (rand() % 51);
					int Trar;
					if (rar <= 4)
						Trar = 0;
					else if (rar <= 19)
						Trar = 1;
					else if (rar <= 34)
						Trar = 2;
					else if (rar <= 44)
						Trar = 3;
					else if (rar <= 49)
						Trar = 4;
					else if (rar == 50)
						Trar = 5;
					
					cout << "Discerning Item..." << endl;

					for (int i = 0; i < 20; i++)
					{
						if (Temp[i].row == y)
						{
							if (Temp[i].col == x)
							{
								cout << "Documented Item Located!" << endl;
								found = true;
							}
						}
						else if (Temp[i].getName() == "Null Object")
						{
							cout << "New Item Located!" << endl;
							Temp[i] = Object(objects[rando].getStat(), objects[rando].getVal(), Trar, objects[rando].getName(), x, y);
							found = true;
						}

						if (found == true)
						{
							cout << "Item Found: " << Temp[i].getName() << endl;
							cout << "Item Rarity: " << Temp[i].getRar() << endl;
							cout << "Item Value: $" << Temp[i].getVal() << endl;
							//Later when "Status" has a use, add a line for the Useability type.

							cout << "Would you like to Collect this item? [Y/N]" << endl;
							cout << "(Type only the letter for your choice)" << endl;
							bool condition;
							cin >> choice;
							if (((choice != "N") && (choice != "n")) && ((choice != "Y") && (choice != "y")))
								condition = false;
							else
								condition = true;
							while (condition == false)
							{
								cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
								cin >> choice;
								if (((choice != "N") && (choice != "n")) && ((choice != "Y") && (choice != "y")))
									condition = false;
								else
									condition = true;
							}
							if ((choice == "Y") || (choice == "y"))
							{
								bool maxed = true;
								for (int I = 0; I < 10; I++)
								{
									if (Items[I].getName() == "Null Object")
										maxed = false;
								}
								if (maxed == true)
									cout << "Unable to Collect, Held Items at Capacity. Item Documented." << endl;
								else
									for (int s = 0; s < 10; s++)
										if (Items[s].getName() == "Null Object")
										{
											Items[s] = Temp[i];
											Temp[i] = Object();
											//remove the Item icon located from both copies of the current Map.
											if (prevTile == '*')
											{
												prevTile = ' ';
												if (thisBoard == 1)
													Board1[subY][subX] = ' ';
												else if (thisBoard == 2)
													Board2[subY][subX] = ' ';
												else if (thisBoard == 3)
													Board3[subY][subX] = ' ';
												else if (thisBoard == 4)
													Board4[subY][subX] = ' ';
											}
											else
											{
												Board[y][x] = ' ';
												if (thisBoard == 1)
													Board1[y][x] = ' ';
												else if (thisBoard == 2)
													Board2[y][x] = ' ';
												else if (thisBoard == 3)
													Board3[y][x] = ' ';
												else if (thisBoard == 4)
													Board4[y][x] = ' ';
											}
											cout << "Item Collected!" << endl;
											s = 10;
										}
								cout << "Enter any input to continue" << endl;
								cin >> null;
								return;
							}
							else if ((choice == "N") || (choice == "n"))
							{
								cout << "Item Documented." << endl;
								cout << "Enter any input to continue" << endl;
								cin >> null;
								return;
								//Can possibly incorporate a way to view the Temp List to recall where discovered Items are.
								//This can also allow for an implementation where items 'may' be lost when resurfacing, instead of always.

								//Portfolio 2 note - Yea, that would require a LOT in order to edit every Item creation call, not doing that, at least not yet.
							}
						}
					}
					if (found == false)
						cout << "Check Fail." << endl;
				}
			}
		}

		if (found == false)
			cout << "No Items Found." << endl;
	}

	void Move()
	{
		//Test to ensure Format, Move the Sub Tile, and Correct Previous Tile.
		bool surf = false;

		bool moving = true;
		bool condition;
		bool block = true;

		bool cross = false;
		cout << "Which direction would you like to move? (Enter W/A/S/D for the directional input, 'Stop' to stop moving)" << endl;
		cin >> mov;
		
		if (prevTile == '~')
		{
			if ((Board[subY][subX + 1] == '~') || (Board[subY][subX - 1] == '~'))
			{
				Air = 201;
				surf = true;
			}
		}

		while (block == true)
		{
			if ((mov == "W") || (mov == "A") || (mov == "S") || (mov == "D") || (mov == "w") || (mov == "a") || (mov == "s") || (mov == "d") || (mov == "Stop") || (mov == "stop"))
				condition = true;
			else
				condition = false;
			while (condition == false)
			{
				cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
				cin >> mov;
				if ((mov == "W") || (mov == "A") || (mov == "S") || (mov == "D") || (mov == "w") || (mov == "a") || (mov == "s") || (mov == "d") || (mov == "Stop") || (mov == "stop"))
					condition = true;
			}

			if ((mov == "W") || (mov == "w"))
			{
				if ((prevTile == '=') && (subY == 0))
				{
					cross = true;
					block = false;
				}
				else if ((Board[getY() - 1][getX()] == 'X') || (Board[getY() - 1][getX()] == '#') || (Board[getY() - 1][getX()] == '0') || (Board[getY() - 1][getX()] == '?'))
				{
					cout << "Cannot move in that direction, please select a different direction." << endl;
					cin >> mov;
				}
				/* Note for next time you work on this:
				* Current Task - Adapting the functions to work for multiple different Boards, and transferring the same Sub object to all of the Boards.
				* 
				* Currently was implementing the Connector functionality.
				* 
				* For Multi-Board interaction, "Board" is still the primary Board utilized. When switching between Boards, Update the old tile, update which Board
				* is the primary Board, place the Sub in the corresponding tile, and update prevTile to ensure correct tile placement on moving away. Subsequently,
				* ensure you order it correctly so that in process, the Display code still works as intended.
				* Functions that edit the Boards globally (Like spawning/collecting loot, or destroying Terrain) should adjust the specific Board (Board[1/2/3/4]),
				* then copy that board to the main Board followed by re-pasting the Sub icon in it's same place. The Sub icon should only exist on the Main Board,
				* but **MUST** exist on the Main Board. In this process, prevTile should remain untouched so moving should still update the last tile correctly.
				* 
				* After "completing" this, create the other Boards on Notability, and import them. Do keep in mind they uniform in position and in formation, and
				* make a Diamond shape when put all together. Also keep in mind the 4th Map's access points will all be blocked by Destructible Terrain.
				* 
				* 
				* Later Task - Destructible Terrain.
				* Add Items to fill the new Objects list size - two should be Dynamite, and identical in stats. Additionally, increase the sizes of the Item/Temp lists.
				* Add the "Use" Action, which displays the Item List by Item Name. Enter a number for the specific item in the list's order, starting at 1. If it does not have a Use,
				* give a Message stating as such - otherwise, display what the item will do and ask for confirmation to use it. This will use the item where the Sub is.
				* 
				* -- For now, it is only Dynamite. Future Implementations could be Weapons if there are hostile Tokens, such as Sea Mines or Harpoon Turrets, or consumable     --
				* -- items that grant instantaneous changes/effects to Variables, such as single-use Air Tanks. (alongside the reprisal of the harsher Air reduction mechanics) --
				* 
				* Additionally with this, the player may not want to sell all their items. Implement the same list feature for when you reach the surface to sell items, but
				* also display the Value of the Item, and (Useable) if it has a Use Case. Enter the item slot you want to sell, starting at 1 - entering "all" will sell All
				* items, as it does currently by default.
				* 
				* -- This can also allow for a randomizing Shop to be added, which can offer more Useable Items, or upgrades to the Sub, such      --
				* -- as Air Capacity/Efficiency, the aforementioned Sea Mines/Harpoon Turrets, increased Storage (Item list size), or more.        --
				* -- If implemented later, note that purchased items are sold back for half value. While purchasing subtracts from Funds, the      --
				* -- Score variable should remain untouched - implement when you make this. Same as Funds, but don't decrease it, and possibly     --
				* -- could have other methods to increase it, such as hostile eliminations, and looting deeper areas. Display this upon Game End   --
				* -- upon Game End for the final Score, as well as current Funds. Do Not display earned Funds upon Losing (dying, no air or enemy) --
				*/

				else
				{
					Board[getY()][getX()] = prevTile;
					prevTile = getTile(getX(), getY() - 1);
					Board[getY() - 1][getX()] = '@';
					subY = getY() - 1;
					prevX = getX();
					prevY = getY();
					block = false;
				}
			}
			else if ((mov == "A") || (mov == "a"))
			{
				if ((prevTile == '=') && (subX == 0))
				{
					cross = true;
					block = false;
				}
				else if ((Board[getY()][getX() - 1] == 'X') || (Board[getY()][getX() - 1] == '#') || (Board[getY()][getX() - 1] == '0') || (Board[getY()][getX() - 1] == '?'))
				{
					cout << "Cannot move in that direction, please select a different direction." << endl;
					cin >> mov;
				}
				else
				{
					Board[getY()][getX()] = prevTile;
					prevTile = getTile(getX() - 1, getY());
					Board[getY()][getX() - 1] = '@';
					subX = getX() - 1;
					prevX = getX();
					prevY = getY();
					block = false;
				}
			}
			else if ((mov == "S") || (mov == "s"))
			{
				if ((prevTile == '=') && (subY == 29))
				{
					cross = true;
					block = false;
				}
				else if ((Board[getY() + 1][getX()] == 'X') || (Board[getY() + 1][getX()] == '#') || (Board[getY() + 1][getX()] == '0') || (Board[getY() + 1][getX()] == '?'))
				{
					cout << "Cannot move in that direction, please select a different direction." << endl;
					cin >> mov;
				}
				else
				{
					Board[getY()][getX()] = prevTile;
					prevTile = getTile(getX(), getY() + 1);
					Board[getY() + 1][getX()] = '@';
					subY = getY() + 1;
					prevX = getX();
					prevY = getY();
					block = false;
				}
			}
			else if ((mov == "D") || (mov == "d"))
			{
				if ((prevTile == '=') && (subX == 14))
				{
					cross = true;
					block = false;
				}
				else if ((Board[getY()][getX() + 1] == 'X') || (Board[getY()][getX() + 1] == '#') || (Board[getY()][getX() + 1] == '0') || (Board[getY()][getX() + 1] == '?'))
				{
					cout << "Cannot move in that direction, please select a different direction." << endl;
					cin >> mov;
				}
				else
				{
					Board[getY()][getX()] = prevTile;
					prevTile = getTile(getX() + 1, getY());
					Board[getY()][getX() + 1] = '@';
					subX = getX() + 1;
					prevX = getX();
					prevY = getY();
					block = false;
				}
			}
			else if ((mov == "Stop") || (mov == "stop"))
				block = false;
		}

		if ((mov == "Stop") || (mov == "stop"))
		{
			cout << "Ending Movement." << endl;
			moving = false;
		}
		else
		{	
			//Clear the output window, and Print out the updated frame of the map
			cout << "\033[2J\033[1;1H";
			cout << "Printing Game Window..." << endl;

			//Check to determine if moving across maps - decided above when direction is input
			if (cross == true)
			{
				/* TO DO:
				* To Preface, if the above "cross" check works as intended, it will cancel out the movement on the current board,
				* then trigger this If to switch which Board is the current board, alongside updating the Sub and previous tiles.
				* 
				* Inside each directional check, check for the current board (respecting which directional connectors appear on
				* which board - by this, I mean don't check for a right-side connector tile on Map 3 like a dumbass), then which
				* specific connector the Sub is currently on top of. From there, Place the Sub on the corresponding connector tile,
				* and replace the old connector tile. Then after all the Directional Connector checks, verify and ensure that
				* prevTile is still a connector tile, fixing it if it is somehow not - after all, you are going from one connector
				* tile to another connector tile, so it should not change anyways. But you can't be too sure, coding is a pathway
				* to dark methods and resources that many would consider to be, unnatural.
				*/
				if ((mov == "W") || (mov == "w"))
				{
					if (subX == 8)
					{
						Board = Board1; // Change Board
						thisBoard = 1; // Change BoardTracker
						Board[29][8] = '@'; // Set Sub on corresponding Tile
						subX = 8; // Update SubX Coords
						subY = 29; // Update SubY Coords
					}
					else if (subX == 9)
					{
						Board = Board1; // Change Board
						thisBoard = 1; // Change BoardTracker
						Board[29][9] = '@'; // Set Sub on corresponding Tile
						subX = 9; // Update SubX Coords
						subY = 29; // Update SubY Coords
					}
				}
				else if ((mov == "A") || (mov == "a"))
				{
					if (thisBoard == 1)
					{
						if (subY == 26)
						{
							Board = Board2; // Change Board
							thisBoard = 2; // Change BoardTracker
							Board[14][14] = '@'; // Set Sub on corresponding Tile
							subX = 14; // Update SubX Coords
							subY = 14; // Update SubY Coords
						}
						else if (subY == 27)
						{
							Board = Board2; // Change Board
							thisBoard = 2; // Change BoardTracker
							Board[15][14] = '@'; // Set Sub on corresponding Tile
							subX = 14; // Update SubX Coords
							subY = 15; // Update SubY Coords
						}
					}
					else if (thisBoard == 3)
					{
						if (subY == 5)
						{
							Board = Board1; // Change Board
							thisBoard = 1; // Change BoardTracker
							Board[16][14] = '@'; // Set Sub on corresponding Tile
							subX = 14; // Update SubX Coords
							subY = 16; // Update SubY Coords
						}
						else if (subY == 6)
						{
							Board = Board1; // Change Board
							thisBoard = 1; // Change BoardTracker
							Board[17][14] = '@'; // Set Sub on corresponding Tile
							subX = 14; // Update SubX Coords
							subY = 17; // Update SubY Coords
						}
						else if(subY == 13)
						{
							Board = Board1; // Change Board
							thisBoard = 1; // Change BoardTracker
							Board[24][14] = '@'; // Set Sub on corresponding Tile
							subX = 14; // Update SubX Coords
							subY = 24; // Update SubY Coords
						}
						else if (subY == 14)
						{
							Board = Board1; // Change Board
							thisBoard = 1; // Change BoardTracker
							Board[25][14] = '@'; // Set Sub on corresponding Tile
							subX = 14; // Update SubX Coords
							subY = 25; // Update SubY Coords
						}
						else if (subY == 25)
						{
							Board = Board4; // Change Board
							thisBoard = 4; // Change BoardTracker
							Board[8][14] = '@'; // Set Sub on corresponding Tile
							subX = 14; // Update SubX Coords
							subY = 8; // Update SubY Coords
						}
						else if (subY == 26)
						{
							Board = Board4; // Change Board
							thisBoard = 4; // Change BoardTracker
							Board[9][14] = '@'; // Set Sub on corresponding Tile
							subX = 14; // Update SubX Coords
							subY = 9; // Update SubY Coords
						}
						else if (subY == 27)
						{
							Board = Board4; // Change Board
							thisBoard = 4; // Change BoardTracker
							Board[10][14] = '@'; // Set Sub on corresponding Tile
							subX = 14; // Update SubX Coords
							subY = 10; // Update SubY Coords
						}
					}
					else if (thisBoard == 4)
					{
						if (subY == 3)
						{
							Board = Board2; // Change Board
							thisBoard = 2; // Change BoardTracker
							Board[20][14] = '@'; // Set Sub on corresponding Tile
							subX = 14; // Update SubX Coords
							subY = 20; // Update SubY Coords
						}
						else if (subY == 4)
						{
							Board = Board2; // Change Board
							thisBoard = 2; // Change BoardTracker
							Board[21][14] = '@'; // Set Sub on corresponding Tile
							subX = 14; // Update SubX Coords
							subY = 21; // Update SubY Coords
						}
					}
				}
				else if ((mov == "S") || (mov == "s"))
				{
					if (subX == 8)
					{
						Board = Board4; // Change Board
						thisBoard = 4; // Change BoardTracker
						Board[0][8] = '@'; // Set Sub on corresponding Tile
						subX = 8; // Update SubX Coords
						subY = 0; // Update SubY Coords
					}
					else if (subX == 9)
					{
						Board = Board4; // Change Board
						thisBoard = 4; // Change BoardTracker
						Board[0][9] = '@'; // Set Sub on corresponding Tile
						subX = 9; // Update SubX Coords
						subY = 0; // Update SubY Coords
					}
				}
				else if ((mov == "D") || (mov == "d"))
				{
					if (thisBoard == 1)
					{
						if (subY == 16)
						{
							Board = Board3; // Change Board
							thisBoard = 3; // Change BoardTracker
							Board[5][0] = '@'; // Set Sub on corresponding Tile
							subX = 0; // Update SubX Coords
							subY = 5; // Update SubY Coords
						}
						else if (subY == 17)
						{
							Board = Board3; // Change Board
							thisBoard = 3; // Change BoardTracker
							Board[6][0] = '@'; // Set Sub on corresponding Tile
							subX = 0; // Update SubX Coords
							subY = 6; // Update SubY Coords
						}
						else if (subY == 24)
						{
							Board = Board3; // Change Board
							thisBoard = 3; // Change BoardTracker
							Board[13][0] = '@'; // Set Sub on corresponding Tile
							subX = 0; // Update SubX Coords
							subY = 13; // Update SubY Coords
						}
						else if (subY == 25)
						{
							Board = Board3; // Change Board
							thisBoard = 3; // Change BoardTracker
							Board[14][0] = '@'; // Set Sub on corresponding Tile
							subX = 0; // Update SubX Coords
							subY = 14; // Update SubY Coords
						}
					}
					else if (thisBoard == 2)
					{
						if (subY == 14)
						{
							Board = Board1; // Change Board
							thisBoard = 1; // Change BoardTracker
							Board[26][0] = '@'; // Set Sub on corresponding Tile
							subX = 0; // Update SubX Coords
							subY = 26; // Update SubY Coords
						}
						else if (subY == 15)
						{
							Board = Board1; // Change Board
							thisBoard = 1; // Change BoardTracker
							Board[27][0] = '@'; // Set Sub on corresponding Tile
							subX = 0; // Update SubX Coords
							subY = 27; // Update SubY Coords
						}
						else if (subY == 20)
						{
							Board = Board4; // Change Board
							thisBoard = 4; // Change BoardTracker
							Board[3][0] = '@'; // Set Sub on corresponding Tile
							subX = 0; // Update SubX Coords
							subY = 3; // Update SubY Coords
						}
						else if (subY == 21)
						{
							Board = Board4; // Change Board
							thisBoard = 4; // Change BoardTracker
							Board[4][0] = '@'; // Set Sub on corresponding Tile
							subX = 0; // Update SubX Coords
							subY = 4; // Update SubY Coords
						}
					}
					else if (thisBoard == 4)
					{
						if (subY == 8)
						{
							Board = Board3; // Change Board
							thisBoard = 3; // Change BoardTracker
							Board[25][0] = '@'; // Set Sub on corresponding Tile
							subX = 0; // Update SubX Coords
							subY = 25; // Update SubY Coords
						}
						else if (subY == 9)
						{
							Board = Board3; // Change Board
							thisBoard = 3; // Change BoardTracker
							Board[26][0] = '@'; // Set Sub on corresponding Tile
							subX = 0; // Update SubX Coords
							subY = 26; // Update SubY Coords
						}
						else if (subY == 10)
						{
							Board = Board3; // Change Board
							thisBoard = 3; // Change BoardTracker
							Board[27][0] = '@'; // Set Sub on corresponding Tile
							subX = 0; // Update SubX Coords
							subY = 27; // Update SubY Coords
						}
					}
				}

				if (prevTile != '=')
					prevTile = '=';
			}

			int x = 0;
			int y = 0;
			if (getX() < 2)
				x = 2;
			else if (getX() > 12)
				x = 12;
			else
				x = getX();

			if (getY() < 2)
				y = 2;
			else if (getY() > 27)
				y = 27;
			else
				y = getY();

			int modx = -2;
			int mody = -2;
			while (mody < 3)
			{
				while (modx < 3)
				{
					cout << Board[y + mody][x + modx];
					modx++;
				}
				modx = -2;
				mody++;
				cout << "\n";
			}
			cout << "\n";

			//Reduce appropriate Air value
			int reduce;
			if (thisBoard == 1)
				reduce = 1;
			else if ((thisBoard == 2) || (thisBoard == 3))
				reduce = 2;
			else if (thisBoard == 4)
				reduce = 4;
			for (int I = 0; I < 4; I++)
				if (Items[I].getName() != "Null Object")
					reduce++;
			Air -= reduce;
			cout << "Air Remaining: " << Air << "/400." << endl;

			//Apply Tile Actions
			if (prevTile == 'O')
			{
				cout << "Reached Air Pocket." << endl;
				Air = 400;
				cout << "Air Refilled." << endl;
				cout << "Enter any input to continue" << endl;
				cin >> null;
			}

			if (prevTile == '~')
			{
				if (surf == false)
				{
					moving = false;
					int fund = 0;
					cout << "Reached Surface Tile." << endl;
					cout << "Air Refilled." << endl;
					Air = 400;
					string decide;
					bool sell;
					bool empty = false;
					cout << "Would you like to Sell any of your Items? [Y/N]" << endl;
					cin >> decide;
					if ((decide == "Y") || (decide == "y"))
					{
						cout << "\033[2J\033[1;1H";
						cout << "Displaying all held Items: (Name, 'Rarity', [Value])" << endl;
						for (int i = 0; i < 10; i++)
						{
							if (Items[i].getName() != "Null Object")
								cout << Items[i].getName() << ", '" << Items[i].getRar() << "' [" << Items[i].getVal() << "]" << endl;
							else if (Items[i].getName() == "Null Object")
								cout << "-" << endl;
						}
						cout << "Please enter an Item Index (1,2,3,4...), 'All' to sell any non-useable item, or 'Done' to finish selling Items" << endl;
						cin >> decide;
						if ((decide != "1") && (decide != "2") && (decide != "3") && (decide != "4") && (decide != "5") &&
							(decide != "6") && (decide != "7") && (decide != "8") && (decide != "9") && (decide != "10") &&
							(decide != "All") && (decide != "all") && (decide != "Done") && (decide != "done"))
							condition = false; //Format Check
						else if ((decide == "Done") || (decide == "done"))
							sell = false;
						else
							sell = true;
						while (condition == false) //Format Corrector
						{
							cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
							cin >> decide;
							if ((decide != "1") && (decide != "2") && (decide != "3") && (decide != "4") && (decide != "5") &&
								(decide != "6") && (decide != "7") && (decide != "8") && (decide != "9") && (decide != "10") &&
								(decide != "All") && (decide != "all") && (decide != "Done") && (decide != "done"))
								condition = false;
							else if ((decide == "Done") || (decide == "done"))
							{
								sell = false;
								condition = true;
							}
							else
							{
								sell = true;
								condition = true;
							}
						}

						while (sell == true)
						{
							//Format Corrector after first Sell.
							while (condition == false)
							{
								cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
								cin >> decide;
								if ((decide != "1") && (decide != "2") && (decide != "3") && (decide != "4") && (decide != "5") &&
									(decide != "6") && (decide != "7") && (decide != "8") && (decide != "9") && (decide != "10") &&
									(decide != "All") && (decide != "all") && (decide != "Done") && (decide != "done"))
									condition = false;
								else if ((decide == "Done") || (decide == "done"))
								{
									sell = false;
									condition = true;
								}
								else
								{
									sell = true;
									condition = true;
								}
							}
							if ((decide == "All") || (decide == "all"))
							{
								for (int i = 0; i < 10; i++)
									if (Items[i].getStat() != 1)
									{
										fund += Items[i].getVal();
										Items[i] = Object();
									}
							}

							//Determines Item Index to Sell based on the Input. If Check/Corrector works as intended, this will not have an issue proceeding.
							if (decide == "1")
							{
								if (Items[0].getName() == "Null Object")
									empty = true;
								else
								{
									fund += Items[0].getVal();
									Items[0] = Object();
								}
							}
							else if (decide == "2")
							{
								if (Items[1].getName() == "Null Object")
									empty = true;
								else
								{
									fund += Items[1].getVal();
									Items[1] = Object();
								}
							}
							else if (decide == "3")
							{
								if (Items[2].getName() == "Null Object")
									empty = true;
								else
								{
									fund += Items[2].getVal();
									Items[2] = Object();
								}
							}
							else if (decide == "4")
							{
								if (Items[3].getName() == "Null Object")
									empty = true;
								else
								{
									fund += Items[3].getVal();
									Items[3] = Object();
								}
							}
							else if (decide == "5")
							{
								if (Items[4].getName() == "Null Object")
									empty = true;
								else
								{
									fund += Items[4].getVal();
									Items[4] = Object();
								}
							}
							else if (decide == "6")
							{
								if (Items[5].getName() == "Null Object")
									empty = true;
								else
								{
									fund += Items[5].getVal();
									Items[5] = Object();
								}
							}
							else if (decide == "7")
							{
								if (Items[6].getName() == "Null Object")
									empty = true;
								else
								{
									fund += Items[6].getVal();
									Items[6] = Object();
								}
							}
							else if (decide == "8")
							{
								if (Items[7].getName() == "Null Object")
									empty = true;
								else
								{
									fund += Items[7].getVal();
									Items[7] = Object();
								}
							}
							else if (decide == "9")
							{
								if (Items[8].getName() == "Null Object")
									empty = true;
								else
								{
									fund += Items[8].getVal();
									Items[8] = Object();
								}
							}
							else if (decide == "10")
							{
								if (Items[9].getName() == "Null Object")
									empty = true;
								else
								{
									fund += Items[9].getVal();
									Items[9] = Object();
								}
							}
							

							//Wipes Output Window, and resets Sell process/confirmation check, with the updated Items list from what item was sold
							cout << "\033[2J\033[1;1H";
							if(empty == true)
								cout << "Invalid Item Index - There is no Item in that slot." << endl;
							else
							{
								cout << "Item(s) Sold. Funds Gained this Dive: $" << fund << endl;
								cout << "Displaying all held Items: (Name, 'Rarity', [Value])" << endl;
							}
							for (int i = 0; i < 10; i++)
							{
								if (Items[i].getName() != "Null Object")
									cout << Items[i].getName() << ", '" << Items[i].getRar() << "' [" << Items[i].getVal() << "]" << endl;
								else if (Items[i].getName() == "Null Object")
									cout << "-" << endl;
							}
							
							cout << "Please enter an Item Index (1,2,3,4...), or 'Done' to finish selling Items" << endl;
							cin >> decide;
							if ((decide != "1") && (decide != "2") && (decide != "3") && (decide != "4") && (decide != "5") &&
								(decide != "6") && (decide != "7") && (decide != "8") && (decide != "9") && (decide != "10") &&
								(decide != "All") && (decide != "all") && (decide != "Done") && (decide != "done"))
								condition = false;
							else if ((decide == "Done") || (decide == "done"))
								sell = false;
							else
								sell = true;
						}
					}
					
					for (int I = 0; I < 20; I++) //wipes saved items found on the Dive.
						Temp[I] = Object();
					cout << "New Funds Scavenged on Dive - $" << fund << endl;
					Funds += fund;
					cout << "Current Funds Total - $" << Funds << endl;
					Dives++;
					cout << "Total Dives Completed: " << Dives << endl;

					cout << "Would you like to conclude your Dives? (Y/N)" << endl;
					cin >> endConf;

					if ((endConf == "N") || (endConf == "n"))
					{
						//clear old treasure locations
						for (int e = 0; e < 8; e++)
						{
							Board1[Locations1[e].y][Locations1[e].x] = ' ';
							Board2[Locations2[e].y][Locations2[e].x] = ' ';
							Board3[Locations3[e].y][Locations3[e].x] = ' ';
							Board4[Locations4[e].y][Locations4[e].x] = ' ';
						}
						//set new treasure locations
						int treasures = rand() % 15 + 1;
						while (treasures > 0)
						{
							int place = rand() % 8;
							int list = rand() % 4 + 1;
							if (list == 1)
								Board1[Locations1[place].y][Locations1[place].x] = '*';
							else if(list == 2)
								Board2[Locations2[place].y][Locations2[place].x] = '*';
							else if (list == 3)
								Board3[Locations3[place].y][Locations3[place].x] = '*';
							else if (list == 4)
								Board4[Locations4[place].y][Locations4[place].x] = '*';
							treasures--;
						}
						//Reset Board to Board1 to match the randomized Loot locations on Map1, and place the Sub back where it's supposed to be.
						Board = Board1;
						Board[subY][subX] = '@';

						cout << "(New Treasure Wave Created)" << endl;
					}
					cout << "Enter any input to continue" << endl;
					cin >> null;
				}
			}
		}
		if (Air < 0)
			return;
		else if (moving == true)
			Move();
		else
			return;
	}

	void Use()
	{
		bool condition = true;
		bool use = false;
		string decide;
		int index;
		cout << "Displaying all held Items:" << endl;
		for (int i = 0; i < 10; i++)
		{
			if (Items[i].getName() != "Null Object")
				cout << Items[i].getName() << endl;
			else if (Items[i].getName() == "Null Object")
				cout << "-" << endl;
		}
		cout << "Please enter an Item Index (1,2,3,4...), or 'Done' to cancel and go back." << endl;
		cin >> decide;
		if ((decide != "1") && (decide != "2") && (decide != "3") && (decide != "4") && (decide != "5") &&
			(decide != "6") && (decide != "7") && (decide != "8") && (decide != "9") && (decide != "10") &&
			(decide != "Done") && (decide != "done"))
			condition = false;
		else if ((decide == "Done") || (decide == "done"))
			return;
		else
			use = true;
		while (condition == false)
		{
			cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
			cin >> decide;
			if ((decide != "1") && (decide != "2") && (decide != "3") && (decide != "4") && (decide != "5") &&
				(decide != "6") && (decide != "7") && (decide != "8") && (decide != "9") && (decide != "10") &&
				(decide != "Done") && (decide != "done"))
				condition = false;
			else if ((decide == "Done") || (decide == "done"))
				return;
			else
			{
				use = true;
				condition = true;
			}
		}

		while (use == true)
		{

			if (decide == "1")
			{
				if (Items[0].getName() == "Null Object")
					cout << "Invalid Item Index - There is no Item in that slot." << endl;
				else
				{
					if (Items[0].getStat() != 1)
						cout << "This Item has no use" << endl;
					else
						use = false;
				}
			}
			else if (decide == "2")
			{
				if (Items[1].getName() == "Null Object")
					cout << "Invalid Item Index - There is no Item in that slot." << endl;
				else
				{
					if (Items[1].getStat() != 1)
						cout << "This Item has no use" << endl;
					else
						use = false;
				}
			}
			else if (decide == "3")
			{
				if (Items[2].getName() == "Null Object")
					cout << "Invalid Item Index - There is no Item in that slot." << endl;
				else
				{
					if (Items[2].getStat() != 1)
						cout << "This Item has no use" << endl;
					else
						use = false;
				}
			}
			else if (decide == "4")
			{
				if (Items[3].getName() == "Null Object")
					cout << "Invalid Item Index - There is no Item in that slot." << endl;
				else
				{
					if (Items[3].getStat() != 1)
						cout << "This Item has no use" << endl;
					else
						use = false;
				}
			}
			else if (decide == "5")
			{
				if (Items[4].getName() == "Null Object")
					cout << "Invalid Item Index - There is no Item in that slot." << endl;
				else
				{
					if (Items[4].getStat() != 1)
						cout << "This Item has no use" << endl;
					else
						use = false;
				}
			}
			else if (decide == "6")
			{
				if (Items[5].getName() == "Null Object")
					cout << "Invalid Item Index - There is no Item in that slot." << endl;
				else
				{
					if (Items[5].getStat() != 1)
						cout << "This Item has no use" << endl;
					else
						use = false;
				}
			}
			else if (decide == "7")
			{
				if (Items[6].getName() == "Null Object")
					cout << "Invalid Item Index - There is no Item in that slot." << endl;
				else
				{
					if (Items[6].getStat() != 1)
						cout << "This Item has no use" << endl;
					else
						use = false;
				}
			}
			else if (decide == "8")
			{
				if (Items[7].getName() == "Null Object")
					cout << "Invalid Item Index - There is no Item in that slot." << endl;
				else
				{
					if (Items[7].getStat() != 1)
						cout << "This Item has no use" << endl;
					else
						use = false;
				}
			}
			else if (decide == "9")
			{
				if (Items[8].getName() == "Null Object")
					cout << "Invalid Item Index - There is no Item in that slot." << endl;
				else
				{
					if (Items[8].getStat() != 1)
						cout << "This Item has no use" << endl;
					else
						use = false;
				}
			}
			else if (decide == "10")
			{
				if (Items[9].getName() == "Null Object")
					cout << "Invalid Item Index - There is no Item in that slot." << endl;
				else
				{
					if (Items[9].getStat() != 1)
						cout << "This Item has no use" << endl;
					else
						use = false;
				}
			}

		}
		index = stoi(decide);
		index--;

		if (Items[index].getName() == "Dynamite")
			cout << "Item: Dynamite. \nDetails: When used, will destroy any Destructible Terrain in a 3x3 space." << endl;
		//else if(Items[index].getName() == "item name")
		//	cout << "Item: (name). \nDetails: (Describe Functionality)" << endl;

		cout << "\nWould you like to use this item? (Y/N)" << endl;
		cin >> decide;
		if ((decide != "Y") && (decide != "y") && (decide != "N") && (decide != "n"))
			condition = false;
		while (condition = false)
		{
			cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
			cin >> decide;
			if ((decide != "Y") && (decide != "y") && (decide != "N") && (decide != "n"))
				condition = false;
			else
				condition = true;
		}

		if ((decide == "Y") || (decide == "y"))
		{
			if (Items[index].getName() == "Dynamite")
			{
				if (prevTile == '=') //Error check/catch to prevent Out of Bound's Crash
				{
					cout << "ERROR | Use of this Item at current location will crash the game. Item cannot be used at this time." << endl;
					return;
				}
				for (int y = subY - 1; y < subY + 2; y++)
				{
					for (int x = subX - 1; x < subX + 2; x++)
						if (Board[y][x] == '?')
						{
							Board[y][x] = ' ';
							if (thisBoard == 1)
								Board1[y][x] = ' ';
							else if (thisBoard == 2)
								Board2[y][x] = ' ';
							else if (thisBoard == 3)
								Board3[y][x] = ' ';
							else if (thisBoard == 4)
								Board4[y][x] = ' ';
						}
				}
				Items[index] = Object();
				cout << "Item Used" << endl;
			}
			//Insert "Else If's" for future Useable Items, if any are made.
		}
		else if ((decide == "N") || (decide == "n"))
			cout << "Shelving the Item to save it for the next game." << endl;

		cout << "Enter any input to continue" << endl;
		cin >> null;
	}

	void End()
	{
		cout << "\033[2J\033[1;1H";
		cout << "G A M E   E N D" << endl;
		if (Air <= 0)
		{
			cout << "Reason - Air Depleted (GAME OVER)\n" << endl;
			cout << "Total Dives Completed: " << Dives << endl;
			cout << "Total Funds Recovered: $" << (Funds / 2) << endl;
			cout << "(Score Reduced to Lose outcome)" << endl;
		}
		else if ((endConf == "Y") || (endConf == "y"))
		{
			cout << "Reason - Expedition Ended (GAME WIN)\n" << endl;
			cout << "Total Dives Completed: " << Dives << endl;
			cout << "Total Funds Recovered: $" << Funds << endl;
			cout << "\n";
		}
		else
		{
			cout << "Reason - Manual Trigger (GAME CLOSE)\n" << endl;
			cout << "Total Dives Completed: " << Dives << endl;
			cout << "Total Funds Recovered: $" << Funds << endl;
			cout << "\n";
		}

		cout << "Thank you for Playing." << endl;
		cout << "Made By: Jason R. Oker (Joker)" << endl;
		return; //ends the entire program.
	}

	void Play()
	{
		//Conditions to End Game while playing, called at end instead of Play() if met.
		if ((Air <= 0) || ((endConf == "Y") || (endConf == "y")))
			endGame = true;
		
		//Recursive chain to manage Play
		if (endGame == false)
		{
			string Action;
			bool check = false;
			cout << "What would you like to do?" << endl;
			cout << "Enter one of the Following Actions:\nMove\nInspect\nUse" << endl;
			cin >> Action;

			while (check == false)
			{
				if ((Action == "End") || (Action == "end"))
				{
					check = true;
					endGame = true;
				}
				else if ((Action != "Move") && (Action != "move") && (Action != "Inspect") && (Action != "inspect") && (Action != "Use") && (Action != "use") && (Action != "Fill") && (Action != "Give"))
				{
					cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
					cin >> Action;
				}
				else
					check = true;
			}

			if ((Action == "Move") || (Action == "move"))
				Move();
			else if ((Action == "Inspect") || (Action == "inspect"))
				Inspect();
			else if ((Action == "Use") || (Action == "use"))
				Use();
			else if (Action == "Fill")
				Air = 500;
			else if (Action == "Give")
			{
				for (int DEV = 0; DEV < 10; DEV++)
				{
					if (Items[DEV].getName() == "Null Object")
					{
						Items[DEV] = objects[10];
						DEV = 10;
					}
				}
			}
			Play();
		}
		else if (endGame == true)
			End();
	}
};

/* OUTLINE:
* PORTFOLIO PART 2
* Fixes from Portfolio 1:
* -Identify and Fix crash/error when moving against Right Map Wall
*     | Fixed - Error was in Printing the Map was O.B.O. (if current horizontal index was +12, set to 12. Was instead 13) |
* -Adjust Action Inputs to not be case-sensitive
*     | Done - Added lowercase Variants to move inputs |
* -Refine moving to allow continuous inputs, instead of declaring "move" each time
*     | Done - Added a Boolean Variable to dictate a recursive call within the Move function, calling itself. |
* 
* New Additions for Portfolio 2:
* -Air Bubbles [Already Done from Portfolio 1]
* -Levers/Doors, allowed to be replaced with Destructible Terrain using Items and utilizing the pre-outlined Status variable (Examples: Dynamite)
* -New Map Screens. In short, bigger map but not in the same one - implement proper connectivity/transferability between them all.
* 
* 
* Process:
* Do Fixes from Portfolio 1 first. They should be self-explanatory, aside from the Move function being internally recursive.
* For Move, have it keep a while loop in itself, and entering "stop" will exit the while loop and end movement. Each move should
* still output the map, adjust air, and output correctly, just containing it to condense repeat moves.
* 
* 
* Now, New Additions for Portfolio 2's Entry:
* Air Bubbles are done already, we can skip that one.
* Replacing Levers/Doors with Destructible Terrain requires to implement Status, and Using Items.
* Will need a "Use" Function. This will output the names of all Items held, and entering an item's slot number (starting on 1)
* will Use the item if it has a use, outputting an error message instead if it does not have a Use (aka, doesn't have Status == 1)
* This will also require an adjustment of the Item Selling on the surface, allowing you to pick which items to sell, and entering "leave"
* to resume Diving. Similar to Use, this will output the Item's Held list and allow you to enter slot numbers, but instead of "using"
* you pick which to Sell.
* (You will also likely need to either buff the Air/reduce Air usage, or implement the complicated theoretical Upgrade system)
* 
* As for Map Screens, The layout will likely be a Diamond Shape, as they're more vertical. The existing Map 1 should only have a connector on
* the Bottom Left and Lower Right. Again, these will need to be made by hand. Connector Tiles should be next to eachother across Connecting Maps.
* Use a "+" or "-" to determine Connecting areas. If you are on a Connector Tile, attempting to move off the map will instead transport the Sub Token
* to the respective space on the Connecting Map. When leaving a Map, Set all the Connector Tiles again for that map.
*   -Map 4 will be a hidden map, accessible by Destructible Terrain. A small pocket in Maps 2 and 3 will contain a higher-rarity Item, but also be
* blocked by Destructible Terrain. This Map will be much narrower and refined, being an old ruin, with less random item spawns and more Treasure
* Item spawns. The Map 4 Treasure Items will have a 10% chance to respawin instead of the normal 5%, due to the sheer depth risk involved.
* 
* Adjust Item Generation to work accross maps. Increase Items Held size, and reset all non-Treasure Item Spawns when reaching surface. Treasure
* Items are the hidden pocket Items, and have set traits to the Items found there: Minimum Rarity, Status 0. They have a 5% chance to respawn when
* reaching the Surface, but do NOT Despawn. As such, they will be marked with a unique Symbol instead of an "*".
* 
* Adjust Air useage minimum based on Current Map - this will be a new Int variable to track the current map the Sub is on. Deeper Maps drain Air
* faster. This minimum should be equivalent to the respective Depth, possibly with a slightly higher base.
* 
* 
* Lastly, once fully tested and ready, one final hurdle exists - Updating the Github and pushing the updated version of the repository to overwrite
* the old one. This, you should just go in on monday to figure out, send an email once everything else is compelte to give the Prof. a head's up.
* 
* 
* Notes During Production:
* GOD DAMN is the new maps a PAIN.
* I gotta make a new class, adjust everything to run through THAT instead, thus needing to move a lot of variables and key functions to it,
* and then I need to re-organize and re-order the whole code to make sure it doesn't annihilate itself.
* ...before I can even actually go make the new maps by hand.
* F U C K.
* Yea I cannot get this done in time. The other parts PALE in comparison to the level of "Fucked." this one integrates into the project.
* ...I just hope Portfolio 3 doesn't require something as fucked as this is.
* 
*/

int main()
{
	srand(time(0));

	string start;

	/* OUTLINE:
	* The "Main" function dictates the game interface. It handles starting it, a
	* While loop to handle the Main Menu display, as well as the condition to end
	* the game, simply returning when the game is ended.
	*/

	cout << "Loading Game Options..." << endl;
	Gameboard b = Gameboard();
	cout << "Loading Complete." << endl;

	cout << "Welcome to Submarine Adventure." << endl;
	cout << "Dive to find treasure, and return to the surface to cash it in. Aim for" << endl;
	cout << "the highest score you can, but be careful to not deplete your air tank.\n" << endl;
	cout << "Type 'Play' to begin, or anything else to close the game." << endl;
	cout << "While running, type 'End' as your Action to close the game (for testing purposes)." << endl;
	cin >> start;

	if (start == "Play")
	{
		cout << "\033[2J\033[1;1H";
		cout << "Rendering Game..." << endl;
		cout << "Printing Game Window..." << endl;
		int x = 0;
		int y = 0;
		if (b.getX() < 2)
			x = 2;
		else if (b.getX() > 12)
			x = 13;
		else
			x = b.getX();

		if (b.getY() < 2)
			y = 2;
		else if (b.getY() > 27)
			y = 27;
		else
			y = b.getY();

		int modx = -2;
		int mody = -2;
		while (mody < 3)
		{
			while (modx < 3)
			{
				cout << b.Board[y + mody][x + modx];
				modx++;
			}
			modx = -2;
			mody++;
			cout << "\n";
		}
		cout << "\n";
		cout << "Air Remaining: " << b.Air << "/200." << endl;
		
		b.Play();
	}
}