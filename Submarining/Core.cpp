#include <iostream>
#include <cstring>
#include <vector>
#include <cstdlib>
#include <string>
#include <fstream>
using namespace std;

/* Outline for Portfolio Part 3
* 
* Issues to fix from Part 2:
* - ...none?
* 
* New Additions:
* - Submarine Upgrades
* - [Xbreakable terrainX] Replaced with: Shop System
* - Saving and Loading Saves for the Game (File Streams)
* 
* Upgrades: (Done?)
* Occurs - Surface Layer
* Can spend your Funds on Upgrades to the Submarine, such as Air Capacity, Air Useage, Radar Boost (View Distance), and Item Capacity.
* Add new Variables to track current Upgrade level
* - For Air Capacity, have this be "MaxAir", which is what Air Pockets and the Surface should refill to.
* - For Air Useage, have this be "AirEff", which is a reduction to Air consumed when moving. The minimum used when moving is always 1,
*   so ensure that with a check.
* - For Item Capacity, implement a "iSize" variable to track the list size. When the size is increased, make a Temp Item List, copy
*   each item to the Temp, then overwrite the old Item list with the Temp List to make it the new Item List.
* 
* Shop: (Done?)
* Occurs - Surface Layer
* Can spend your Funds on Various Items to utilize while Exploring. When you reach the Surface, a few options from a list of options
* will be randomly selected and displayed in the shop, with only one of each available at a time. When Bought, it should add the Item
* to the Item List in the first open slot, and remove it from the Shop.
* Possible Items:
* - Dynamite. Works the same as the Looted ones, but a more consistent method to obtain
* - O2 Tank. When Used, refills the Air as if you had gone into an Air Pocket
* - Sonar. When Used, will inform you how many Treasure Tokens are on the current map
* 
* Saving: (Done?)
* (this one needs research as it requires FileStreams)
* Your main tip you got was to implement this in a separate class.
* If possible, Check for Loading a Save before the Game begins it's recursive calls.
* Additionaly, add a "Save" option when Reaching the Surface, which will save the run to a file, however that works.
* 
* Test it all at same time after full implementation.
*/

class Object
{
private:
public:
	int Status;
	int Value;
	int Rarity;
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
		else if (Rarity > 6)
			Rarity = 6;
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
		else if (Rarity > 6)
			Rarity = 6;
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
		else if (Rarity == 6)
			return "Flawless";
		else
			return "(Object Reference)";
	}

	int getRare()
	{
		return Rarity;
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
	int Funds = 0;
	int Score = 0;
	int Air;
	Object Items[15]; //modified only when used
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

	// "Upgrades" Variable Trackers
	int MaxAir = 200;
	int MAirLV = 0;

	int AirEff = 0;
	int EAirLV = 0;
	
	int iSize = 5;
	int ISizeLV = 0;

	bool Radar = false;
	//This one is a useable item for temporary benefit. The timeframe is the current Dive when used.

	Gameboard(size_t rows = 30, size_t cols = 15, char placeholder = '.')
		: Board(rows, std::vector<char>(cols, placeholder)),
		Board1(rows, std::vector<char>(cols, placeholder)),
		Board2(rows, std::vector<char>(cols, placeholder)),
		Board3(rows, std::vector<char>(cols, placeholder)),
		Board4(rows, std::vector<char>(cols, placeholder))
		//Assigning placeholders to instantiate the 2d Vectors before modifying to allow for said modification.
	{
		Air = MaxAir;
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

	void SaveGame()
	{
		ofstream SaveFile("Save.txt");

		if (SaveFile.is_open())
		{
			//Standard Variables
			SaveFile << Dives << endl;
			SaveFile << Score << endl;
			SaveFile << Funds << endl;
			SaveFile << Air << endl;
			cout << "Saved Game Variables" << endl;

			SaveFile << thisBoard << endl;
			cout << "Saved Board Tracker" << endl;

			SaveFile << subY << endl;
			SaveFile << subX << endl;
			cout << "Saved Sub Coords" << endl;

			SaveFile << prevY << endl;
			SaveFile << prevX << endl;
			SaveFile << prevTile << endl;
			cout << "Saved Previous Tile Info" << endl;

			//Upgrade Variables
			SaveFile << MaxAir << endl;
			SaveFile << MAirLV << endl;
			cout << "Saved Max Air Upgrade Var's" << endl;

			SaveFile << AirEff << endl;
			SaveFile << EAirLV << endl;
			cout << "Saved Air Eff. Upgrade Var's" << endl;

			SaveFile << iSize << endl;
			SaveFile << ISizeLV << endl;
			cout << "Saved Item List Upgrade Var's" << endl;

			//Item List
			for (int i = 0; i <= iSize; i++)
			{
				SaveFile << Items[i].Name << endl;
				SaveFile << Items[i].Status << endl;
				SaveFile << Items[i].Value << endl;
				SaveFile << Items[i].Rarity << endl;
			}
			cout << "Saved Active Item List" << endl;

			//Current State of Maps in Order
			for (int r = 0; r < 30; r++)
			{
				for (int c = 0; c < 15; c++)
					SaveFile << Board1[r][c];
				SaveFile << endl;
			}
			cout << "Saved Map 1" << endl;

			for (int r = 0; r < 30; r++)
			{
				for (int c = 0; c < 15; c++)
					SaveFile << Board2[r][c];
				SaveFile << endl;
			}
			cout << "Saved Map 2" << endl;

			for (int r = 0; r < 30; r++)
			{
				for (int c = 0; c < 15; c++)
					SaveFile << Board3[r][c];
				SaveFile << endl;
			}
			cout << "Saved Map 3" << endl;

			for (int r = 0; r < 30; r++)
			{
				for (int c = 0; c < 15; c++)
					SaveFile << Board4[r][c];
				SaveFile << endl;
			}
			cout << "Saved Map 4" << endl;
		}

		SaveFile.close();
		cout << "File Closed and fully Saved. Press a key to proceed." << endl;
		cin >> null;
	}

	void LoadGame()
	{
		ifstream SaveFile("Save.txt");

		if (SaveFile.is_open())
		{
			cout << "Save File Successfully Found. Compiling Data..." << endl;

			//Standard Variables
			SaveFile >> Dives;
			SaveFile >> Score;
			SaveFile >> Funds;
			SaveFile >> Air;

			SaveFile >> thisBoard;

			SaveFile >> subY;
			SaveFile >> subX;
			
			SaveFile >> prevY;
			SaveFile >> prevX;
			SaveFile >> prevTile;

			//Upgrade Variables
			SaveFile >> MaxAir;
			SaveFile >> MAirLV;

			SaveFile >> AirEff;
			SaveFile >> EAirLV;

			SaveFile >> iSize;
			SaveFile >> ISizeLV;

			//Item List
			SaveFile.ignore();
			for (int i = 0; i <= iSize; i++)
			{
				getline(SaveFile, Items[i].Name);
				SaveFile >> Items[i].Status;
				SaveFile >> Items[i].Value;
				SaveFile >> Items[i].Rarity;
				SaveFile.ignore();
			}

			//Current State of Map Files
			for (int r = 0; r < 30; r++)
			{
				for (int c = 0; c < 15; c++)
					Board1[r][c] = SaveFile.get();
				SaveFile.ignore();
			}
			for (int r = 0; r < 30; r++)
			{
				for (int c = 0; c < 15; c++)
					Board2[r][c] = SaveFile.get();
				SaveFile.ignore();
			}
			for (int r = 0; r < 30; r++)
			{
				for (int c = 0; c < 15; c++)
					Board3[r][c] = SaveFile.get();
				SaveFile.ignore();
			}
			for (int r = 0; r < 30; r++)
			{
				for (int c = 0; c < 15; c++)
					Board4[r][c] = SaveFile.get();
				SaveFile.ignore();
			}
		}
		else
			cout << "No Save File was Found. Game will begin off of a new File." << endl;

		cout << "Enter any key to Open the game." << endl;

		SaveFile.close();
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
								for (int I = 0; I <= iSize; I++)
								{
									if (Items[I].getName() == "Null Object")
										maxed = false;
								}
								if (maxed == true)
									cout << "Unable to Collect, Held Items at Capacity. Item Documented." << endl;
								else
									for (int s = 0; s <= iSize; s++)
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
											s = iSize;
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
				Air = MaxAir;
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
			if (Radar == false)
			{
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
			}
			else if (Radar == true)
			{
				if (getX() < 4)
					x = 4;
				else if (getX() > 10)
					x = 10;
				else
					x = getX();

				if (getY() < 4)
					y = 4;
				else if (getY() > 25)
					y = 25;
				else
					y = getY();

				int modx = -4;
				int mody = -4;
				while (mody < 5)
				{
					while (modx < 5)
					{
						cout << Board[y + mody][x + modx];
						modx++;
					}
					modx = -4;
					mody++;
					cout << "\n";
				}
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
			reduce -= AirEff;
			if (reduce < 0)
				reduce = 1;
			Air -= reduce;
			cout << "Air Remaining: " << Air << "/" << MaxAir << "." << endl;

			//Apply Tile Actions
			if (prevTile == 'O')
			{
				cout << "Reached Air Pocket." << endl;
				Air = MaxAir;
				cout << "Air Refilled." << endl;
			}

			if (prevTile == '~')
			{
				if (surf == false)
				{					
					bool action = true;
					int fund = 0;
					moving = false;
					cout << "Reached Surface Tile." << endl;
					cout << "Air Refilled." << endl;
					Air = MaxAir;
					if (Radar == true)
					{
						Radar = false;
						cout << "Radar Boost Expired." << endl;
					}
					string decide;
					bool sell;
					bool up;
					bool buy;
					bool empty = false;
					int socket = 0;

					//Determine the available Item Shop when resurfacing.
					Object Shop[4];
					for (int i = 0; i < 4; i++)
					{
						int rando = rand() % 7;
						if (rando == 0)
							Shop[i] = Object(1, 50, 0, "O2 Tank");
						else if (rando == 1)
							Shop[i] = Object(1, 30, 0, "Dynamite");
						else if (rando == 2)
							Shop[i] = Object(1, 10, 0, "Sonar");
						else if (rando == 3)
							Shop[i] = Object(1, 50, 0, "Itemizer");
						else if (rando == 4)
							Shop[i] = Object(1, 30, 0, "Dynamite");
						else if (rando == 5)
							Shop[i] = Object(1, 75, 0, "Duplicator");
						else if (rando == 6)
							Shop[i] = Object(1, 50, 0, "Radar Boost");
					}

					while (action == true)
					{
						cout << "Would you like to Sell/Buy Items, or Purchase any Upgrades? [Sell, Buy, Upgrade, Leave]" << endl;
						cin >> decide;

						// Selling
						if ((decide == "sell") || (decide == "Sell"))
						{
							sell = true;
							condition = false;
							cout << "\033[2J\033[1;1H";
							cout << "Displaying all held Items: (Name, 'Rarity', [Value])" << endl;
							for (int i = 0; i <= iSize; i++)
							{
								if (Items[i].getName() != "Null Object")
									cout << Items[i].getName() << ", '" << Items[i].getRar() << "' [" << Items[i].getVal() << "]" << endl;
								else if (Items[i].getName() == "Null Object")
									cout << "-" << endl;
							}
						
							while (sell == true)
							{
								//Format Corrector. Sell Process defaults to here 
								while (condition == false)
								{
									cout << "Please enter an Item Index (0,1,2,3,4...), 'All' to sell any non-useable item, or 'Done' to finish selling Items" << endl;
									cin >> decide;

									if ((decide == "Done") || (decide == "done"))
									{
										sell = false;
										condition = true;
									}
									else if ((decide == "All") || (decide == "all"))
										condition = true;
									else
									{
										try
										{
											socket = stoi(decide);
											condition = true;
										}
										catch (invalid_argument)
										{
											condition = false;
										}
										catch (out_of_range)
										{
											condition = false;
										}
									}

									if (condition == false)
										cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
								}

								if ((decide == "All") || (decide == "all"))
								{
									for (int i = 0; i <= iSize; i++)
										if (Items[i].getStat() != 1)
										{
											fund += Items[i].getVal();
											Items[i] = Object();
										}
									Funds += fund;
								}
								else if ((decide != "All") && (decide != "all") && (decide != "Done") && (decide != "done"))
									socket = stoi(decide);

								//Determines Item Index to Sell based on the Input. If Check/Corrector works as intended, this will not have an issue proceeding.
								if (sell == true)
								{
									if (socket < 0)
										cout << "|ERROR - Invalid Item Index. The Index Input Cannot be Negative.|" << endl;
									else if (socket > iSize)
										cout << "|ERROR - Invalid Item Index. The Index Input Cannot be Larger than the Item List Size.|" << endl;
									else
										if (Items[socket].getName() == "Null Object")
											empty = true;
										else
										{
											fund += Items[socket].getVal();
											Funds += Items[socket].getVal();
											Items[socket] = Object();
										}
								
									//Wipes Output Window, and resets Sell process/confirmation check, with the updated Items list from what item was sold
									cout << "\033[2J\033[1;1H";
									if (empty == true)
										cout << "Invalid Item Index - There is no Item in that slot." << endl;
									else
									{
										cout << "Item(s) Sold. Funds Gained this Dive: $" << fund << endl;
										cout << "Displaying all held Items: (Name, 'Rarity', [Value])" << endl;
									}
									for (int i = 0; i <= iSize; i++)
									{
										if (Items[i].getName() != "Null Object")
											cout << Items[i].getName() << ", '" << Items[i].getRar() << "' [" << Items[i].getVal() << "]" << endl;
										else if (Items[i].getName() == "Null Object")
											cout << "-" << endl;
									}
									condition = false; //sets back to the Format Checker
								}
							}
						}
						else if ((decide == "buy") || (decide == "Buy"))
						{
							bool fail = true;
							buy = true;
							condition = false;
							cout << "\033[2J\033[1;1H";
							cout << "Displaying all available Items: (Name, Cost)" << endl;
							for (int i = 0; i < 4; i++)
							{
								if (Shop[i].getName() != "Null Object")
									cout << Shop[i].getName() << ", [" << Shop[i].getVal()*5 << "]" << endl;
								else if (Shop[i].getName() == "Null Object")
									cout << "-" << endl;
							}

							while (buy == true)
							{
								bool pass = false;
								//Format corrector.
								while (condition == false)
								{
									cout << "Please select the item you'd like to purchase [1,2,3,4], or 'Done' to go back." << endl;
									cin >> decide;
									if ((decide != "1") && (decide != "2") && (decide != "3") &&
										(decide != "4") && (decide != "Done") && (decide != "done"))
										condition = false;
									else if ((decide == "Done") || (decide == "done"))
									{
										buy = false;
										condition = true;
									}
									else
										condition = true;

									if (condition == false)
										cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
								}

								if (decide == "1")
								{
									if (Shop[0].getName() == "Null Object")
										cout << "This Item Slot is Empty. You cannot purchase nothing." << endl;
									else
									{
										cout << "\033[2J\033[1;1H";
										cout << "Item:" << Shop[0].getName() << endl;
										cout << "Price:" << Shop[0].getVal() * 5 << endl;
										cout << "\nWould you like to buy this? [Y/N]" << endl;
										cin >> decide;
										if ((decide == "Y") || (decide == "y"))
										{
											if (Funds >= Shop[0].getVal() * 5)
											{
												Funds -= Shop[0].getVal() * 5;
												for (int n = 0; n <= iSize; n++)
												{
													if (Items[n].getName() == "Null Object")
													{
														Items[n] = Shop[0];
														n = iSize + 1;
													}
												}
												cout << "Item Bought" << endl;
												Shop[0] = Object();
												fail = false;
											}
											else
												fail = true;
										}
										else if ((decide == "N") || (decide == "n"))
											pass = false;
									}
								}

								if (decide == "2")
								{
									if (Shop[1].getName() == "Null Object")
										cout << "This Item Slot is Empty. You cannot purchase nothing." << endl;
									else
									{
										cout << "\033[2J\033[1;1H";
										cout << "Item:" << Shop[1].getName() << endl;
										cout << "Price:" << Shop[1].getVal() * 5 << endl;
										cout << "\nWould you like to buy this? [Y/N]" << endl;
										cin >> decide;
										if ((decide == "Y") || (decide == "y"))
										{
											if (Funds >= Shop[1].getVal() * 5)
											{
												Funds -= Shop[1].getVal() * 5;
												for (int n = 0; n <= iSize; n++)
												{
													if (Items[n].getName() == "Null Object")
													{
														Items[n] = Shop[1];
														n = iSize + 1;
													}
												}
												cout << "Item Bought" << endl;
												Shop[1] = Object();
												fail = false;
											}
											else
												fail = true;
										}
										else if ((decide == "N") || (decide == "n"))
											pass = false;
									}
								}

								if (decide == "3")
								{
									if (Shop[2].getName() == "Null Object")
										cout << "This Item Slot is Empty. You cannot purchase nothing." << endl;
									else
									{
										cout << "\033[2J\033[1;1H";
										cout << "Item:" << Shop[2].getName() << endl;
										cout << "Price:" << Shop[2].getVal() * 5 << endl;
										cout << "\nWould you like to buy this? [Y/N]" << endl;
										cin >> decide;
										if ((decide == "Y") || (decide == "y"))
										{
											if (Funds >= Shop[2].getVal() * 5)
											{
												Funds -= Shop[2].getVal() * 5;
												for (int n = 0; n <= iSize; n++)
												{
													if (Items[n].getName() == "Null Object")
													{
														Items[n] = Shop[2];
														n = iSize + 1;
													}
												}
												cout << "Item Bought" << endl;
												Shop[2] = Object();
												fail = false;
											}
											else
												fail = true;											
										}
										else if ((decide == "N") || (decide == "n"))
											pass = false;
									}
								}

								if (decide == "4")
								{
									if (Shop[3].getName() == "Null Object")
										cout << "This Item Slot is Empty. You cannot purchase nothing." << endl;
									else
									{
										cout << "\033[2J\033[1;1H";
										cout << "Item:" << Shop[3].getName() << endl;
										cout << "Price:" << Shop[3].getVal() * 5 << endl;
										cout << "\nWould you like to buy this? [Y/N]" << endl;
										cin >> decide;
										if ((decide == "Y") || (decide == "y"))
										{
											if (Funds >= Shop[3].getVal() * 5)
											{
												Funds -= Shop[3].getVal() * 5;
												for (int n = 0; n <= iSize; n++)
												{
													if (Items[n].getName() == "Null Object")
													{
														Items[n] = Shop[3];
														n = iSize + 1;
													}
												}
												cout << "Item Bought" << endl;
												Shop[3] = Object();
												fail = false;
											}
											else
												fail = true;
										}
										else if ((decide == "N") || (decide == "n"))
											pass = false;
									}
								}

								if (pass == true)
								{
									if (fail == true)
										cout << "Insufficient Funds to purchase Item." << endl;
									else if (fail == false)
										cout << "Item Purchased." << endl;
									cout << "Available Funds: " << Funds << endl;
									cout << "Displaying all available Items: (Name, Cost)" << endl;
									for (int i = 0; i < 4; i++)
									{
										if (Shop[i].getName() != "Null Object")
											cout << Shop[i].getName() << ", [" << Shop[i].getVal() * 5 << "]" << endl;
										else if (Shop[i].getName() == "Null Object")
											cout << "-" << endl;
									}
								}
								condition = false; //sets back to the Format Checker
								if ((decide == "Done") || (decide == "done"))
									buy = false;
								else
									buy = true;
							}
						}
						else if ((decide == "upgrade") || (decide == "Upgrade"))
						{
							up = true;
							int cost;

							cout << "\033[2J\033[1;1H";
							while (up == true)
							{
								cout << "Here are all the possible Upgrades that can be made to your Sub, alongside their current value:" << endl;

								cout << "\n Total Air Capacity: " << MAirLV << "  (Maximum Air: 600, 4)" << endl;
								cout << "Air Efficiency: " << EAirLV << "  (Maximum Air Efficiency: 5)" << endl;
								cout << "Item Storage: " << ISizeLV << "  (Maximum Item Storage LV: 10)" << endl;

								cout << "Which would you like to Upgrade? (AirC, AirE, ISize, Done to go back)" << endl;
								condition = false;
								while (condition == false)
								{
									cin >> decide;
									if ((decide == "AirC") || (decide == "AirE") || (decide == "ISize"))
										condition = true;
									else if ((decide == "Done") || (decide == "done"))
									{
										up = false;
										condition = true;
									}
									else
										condition = false;

									if (condition == false)
										cout << "|ERROR - Improper entry Format. Please use the requested format.|" << endl;
								}

								if (up == true)
								{
									if (decide == "AirC")
									{
										if (MAirLV == 4)
											cout << "Air Capacity is at it's Highest Level and cannot be upgraded further." << endl;
										else
										{
											cost = 250 * (MAirLV + 1);
											cout << "\033[2J\033[1;1H";
											cout << "Upgrade type: Air Capacity" << endl;
											cout << "Current Air Capacity: " << MaxAir << " (Level " << MAirLV << "/4)" << endl;
											cout << "Upgrade Cost: $" << cost << endl;
											cout << "Current Funds: $" << Funds << endl;

											if (Funds < cost)
												cout << "Insufficient Funds to purchase this Upgrade." << endl;
											else
											{
												cout << "Would you like to obtain this upgrade? (Y/N)" << endl;
												
												condition = false;
												while (condition == false)
												{
													cin >> decide;

													if ((decide == "Y") || (decide == "y"))
													{
														condition = true;
														MAirLV++;
														MaxAir += 100;
														Air = MaxAir;
														Funds -= cost;
														cost = 0;
														cout << "Upgrade Purchased and Applied." << endl;
													}
													else if ((decide == "N") || (decide == "n"))
													{
														condition = true;
													}
													else
														cout << "|ERROR - Improper entry Format. Please use the requested format.|" << endl;
												}
											}
										}
									}

									else if (decide == "AirE")
									{
										if (EAirLV == 5)
											cout << "Air Efficiency is at it's Highest Level and cannot be upgraded further." << endl;
										else
										{
											cost = 325 * (EAirLV + 1);
											cout << "\033[2J\033[1;1H";
											cout << "Upgrade type: Air Efficiency" << endl;
											cout << "Current Air Efficiency: " << AirEff << " (Level " << EAirLV << "/5)" << endl;
											cout << "Upgrade Cost: $" << cost << endl;
											cout << "Current Funds: $" << Funds << endl;

											if (Funds < cost)
												cout << "Insufficient Funds to purchase this Upgrade." << endl;
											else
											{
												cout << "Would you like to obtain this upgrade? (Y/N)" << endl;

												condition = false;
												while (condition == false)
												{
													cin >> decide;

													if ((decide == "Y") || (decide == "y"))
													{
														condition = true;
														EAirLV++;
														Funds -= cost;
														cost = 0;
														cout << "Upgrade Purchased and Applied." << endl;
													}
													else if ((decide == "N") || (decide == "n"))
													{
														condition = true;
													}
													else
														cout << "|ERROR - Improper entry Format. Please use the requested format.|" << endl;
												}
											}
										}
									}

									if (decide == "ISize")
									{
										if (ISizeLV == 10)
											cout << "Air Efficiency is at it's Highest Level and cannot be upgraded further." << endl;
										else
										{
											cost = 150 * (ISizeLV + 1);
											cout << "\033[2J\033[1;1H";
											cout << "Upgrade type: Air Efficiency" << endl;
											cout << "Current Item Capacity: " << iSize + 1 << " (Level " << ISizeLV << "/10)" << endl;
											cout << "Upgrade Cost: $" << cost << endl;
											cout << "Current Funds: $" << Funds << endl;

											if (Funds < cost)
												cout << "Insufficient Funds to purchase this Upgrade." << endl;
											else
											{
												cout << "Would you like to obtain this upgrade? (Y/N)" << endl;

												condition = false;
												while (condition == false)
												{
													cin >> decide;

													if ((decide == "Y") || (decide == "y"))
													{
														condition = true;
														ISizeLV++;
														iSize++;
														Funds -= cost;
														cost = 0;
														cout << "Upgrade Purchased and Applied." << endl;
													}
													else if ((decide == "N") || (decide == "n"))
													{
														condition = true;
													}
													else
														cout << "|ERROR - Improper entry Format. Please use the requested format.|" << endl;
												}
											}
										}
									}
								}
							}
						}
						else if ((decide == "leave") || (decide == "Leave"))
							action = false;
						else
							cout << "|ERROR - Improper entry Format. Please use the requested format.|" << endl;
					}

					for (int I = 0; I < 20; I++) //wipes saved items found on the Dive.
						Temp[I] = Object();
					cout << "New Funds Scavenged on Dive - $" << fund << endl;
					cout << "Current Funds Total - $" << Funds << endl;
					Score += fund;
					cout << "Current Score - " << Score << endl;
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
					cout << "Would you like to Save your Progress? (Y/N)" << endl;
					condition = false;
					while (condition == false)
					{
						cin >> decide;
						if ((decide == "Y") || (decide == "y"))
						{
							condition = true;
							SaveGame();
						}
						else if ((decide == "N") || (decide == "n"))
							condition = true;
						else
							condition = false;

						if (condition == false)
							cout << "|ERROR - Improper entry Format. Please use the requested format.|" << endl;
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
		bool condition = false;
		bool use = false;
		string decide;
		int index = 0;
		cout << "Displaying all held Items:" << endl;
		for (int i = 0; i <= iSize; i++)
		{
			if (Items[i].getName() != "Null Object")
				cout << Items[i].getName() << endl;
			else if (Items[i].getName() == "Null Object")
				cout << "-" << endl;
		}

		//Format Checker
		while (condition == false)
		{
			cout << "Please enter an Item Index (0,1,2,3,4...), or 'Done' to cancel and go back." << endl;
			cin >> decide;

			if ((decide == "Done") || (decide == "done"))
				return;
			else
			{
				try
				{
					index = stoi(decide);
					condition = true;
				}
				catch (invalid_argument)
				{
					condition = false;
				}
				catch (out_of_range)
				{
					condition = false;
				}
			}

			if (condition == false)
				cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
		}

		if (index < 0)
			cout << "|ERROR - Invalid Item Index. The Index Input Cannot be Negative.|" << endl;
		else if (index > iSize)
			cout << "|ERROR - Invalid Item Index. The Index Input Cannot be Larger than the Item List Size.|" << endl;
		else
		{
			if (Items[index].getName() == "Null Object")
			{
				cout << "Invalid Item Index - There is no Item in that slot." << endl;
				use = false;
			}
			else
			{
				if (Items[index].getStat() != 1)
				{
					cout << "This Item has no use" << endl;
					use = false;
				}
				else
					use = true;
			}
		}

		if (use == true)
		{
			if (Items[index].getName() == "Dynamite")
				cout << "Item: Dynamite. \nDetails: When used, will destroy any Destructible Terrain in a 3x3 space." << endl;

			else if (Items[index].getName() == "O2 Tank")
				cout << "Item: O2 Tank. \nDetails: Refills the Sub's Air to full capacity." << endl;

			else if (Items[index].getName() == "Sonar")
				cout << "Item: Sonar. \nDetails: Scans the current Map for the total number of Treasures remaining on it." << endl;

			else if (Items[index].getName() == "Itemizer")
				cout << "Item: Itemizer. \nDetails: Upgrades the Rarity of an Item you currently possess." << endl;

			else if (Items[index].getName() == "Duplicator")
				cout << "Item: Duplicator. \nDetails: Duplicates an item you currently possess, replacing this one." << endl;

			else if (Items[index].getName() == "Radar Boost")
				cout << "Item: Radar Boost. \nDetails: Greatly Improves the range at which the Sub can see while on this Dive." << endl;
			
			cout << "\nWould you like to use this item? (Y/N)" << endl;
			condition = false;
			while (condition == false)
			{
				cin >> decide;
				if ((decide != "Y") && (decide != "y") && (decide != "N") && (decide != "n"))
					condition = false;
				else
					condition = true;

				if (condition == false)
					cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
			}

			if ((decide == "Y") || (decide == "y"))
			{
				if (Items[index].getName() == "Dynamite")
				{
					if (prevTile == '=') //Error check/catch to prevent Out of Bound's Crash
					{
						cout << "|ERROR - Use of this Item at current location will crash the game. Item cannot be used at this time.|" << endl;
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

				else if (Items[index].getName() == "O2 Tank")
				{
					Air = MaxAir;
					Items[index] = Object();
					cout << "Item Used" << endl;
				}

				else if (Items[index].getName() == "Sonar")
				{
					int count = 0;
					for (int c = 0; c < 30; c++)
						for (int r = 0; r < 15; r++)
							if (Board[c][r] == '*')
								count++;
							else if (Board[c][r] == '@')
								if (&prevTile == "*")
									count++;

					cout << "There are " << count << " Treasures on this Map." << endl;
					Items[index] = Object();
					cout << "Item Used" << endl;
				}

				else if (Items[index].getName() == "Itemizer")
				{
					int socket;
					condition = false;
					while (condition == false)
					{
						cout << "Displaying Item List... [Format: 'Name', (Rarity)]" << endl;
						for (int l = 0; l < iSize; l++)
						{
							if (Items[l].getName() == "Null Object")
								cout << "~" << endl;
							else
								cout << Items[l].getName() << " (" << Items[l].getRar() << ")" << endl;
						}
						
						cout << "Please select the Item Index (0,1,2,3,4...) you would like to use this on, or 'None' to cancel." << endl;
						cin >> decide;
						if ((decide == "None") || (decide == "none"))
							condition = true;

						try
						{
							socket = stoi(decide);
							condition = true;
						}
						catch (invalid_argument)
						{
							condition = false;
						}
						catch (out_of_range)
						{
							condition = false;
						}


						if (condition == false)
							cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
					}
					if (socket == index)
						cout << "You cannot use the Itemizer on itself." << endl;
					else if (Items[socket].getName() == "Null Object")
						cout << "You cannot use the Itemizer on a nonexistent Object." << endl;
					else if (socket > iSize)
						cout << "You cannot use the Itemizer with item slots you do not possess." << endl;
					else
					{						
						if (Items[socket].getRare() == 6)
							cout << "Item is at highest possible Rarity, cannot use Itemizer on it." << endl;
						else
						{
							Items[socket] = Object(Items[socket].getStat(), Items[socket].getVal(), (Items[socket].getRare() + 1), Items[socket].getName());

							Items[index] = Object();
							cout << "Item Used" << endl;
						}
					}
				}

				else if (Items[index].getName() == "Duplicator")
				{
					int socket;
					condition = false;
					while (condition == false)
					{
						cout << "Displaying Item List... [Format: 'Name', (Rarity)]" << endl;
						for (int l = 0; l < iSize; l++)
						{
							if (Items[l].getName() == "Null Object")
								cout << "~" << endl;
							else
								cout << Items[l].getName() << " (" << Items[l].getRar() << ")" << endl;
						}

						cout << "Please select the Item Index (0,1,2,3,4...) you would like to use this on, or 'None' to cancel." << endl;
						cin >> decide;
						if ((decide == "None") || (decide == "none"))
							condition = true;

						try
						{
							socket = stoi(decide);
							condition = true;
						}
						catch (invalid_argument)
						{
							condition = false;
						}
						catch (out_of_range)
						{
							condition = false;
						}


						if (condition == false)
							cout << "|ERROR - Improper Prompt Response Format. Please use the requested Format for Response.|" << endl;
					}
					if (socket == index)
						cout << "You cannot use the Duplicator on itself." << endl;
					else if (Items[socket].getName() == "Null Object")
						cout << "You cannot use the Duplicator on a nonexistent Object." << endl;
					else if (socket > iSize)
						cout << "You cannot use the Duplicator with item slots you do not possess." << endl;
					else
					{
						Items[index] = Object(Items[socket].getStat(), Items[socket].getVal(), (Items[socket].getRare()), Items[socket].getName());
						cout << "Item Used" << endl;
					}
				}

				else if (Items[index].getName() == "Radar Boost")
				{
					Radar = true;
					cout << "Radar Boost Enabled." << endl;
					Items[index] = Object();
					cout << "Item Used" << endl;
				}
				//Insert "Else If's" for future Useable Items, if any are made.

			}
			else if ((decide == "N") || (decide == "n"))
				cout << "Shelving the Item to save it for the next game." << endl;
		}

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
			cout << "Total Score:" << (Score / 2) << endl;
			cout << "(Score Reduced to Lose outcome)" << endl;
		}
		else if ((endConf == "Y") || (endConf == "y"))
		{
			cout << "Reason - Expedition Ended (GAME WIN)\n" << endl;
			cout << "Total Dives Completed: " << Dives << endl;
			cout << "Total Score:" << Score << endl;
			cout << "\n";
		}
		else
		{
			cout << "Reason - Manual Trigger (GAME CLOSE)\n" << endl;
			cout << "Total Dives Completed: " << Dives << endl;
			cout << "Total Score:" << Score << endl;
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
				else if ((Action != "Move") && (Action != "move") && (Action != "Inspect") && (Action != "inspect") && (Action != "Use") && (Action != "use") && (Action != "Fill") && (Action != "Give") && (Action != "Pay"))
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
				for (int DEV = 0; DEV <= iSize; DEV++)
				{
					if (Items[DEV].getName() == "Null Object")
					{
						Items[DEV] = objects[10];
						DEV = iSize + 1;
					}
				}
			}
			else if (Action == "Pay")
				Funds += 100;
			Play();
		}
		else if (endGame == true)
			End();
	}
};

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
	cout << "Type 'Play' to begin, 'Load' to attempt loading an existing Save, or anything else to close the game." << endl;
	cout << "While running, type 'End' as your Action to close the game (for testing purposes)." << endl;
	cin >> start;

	if (start == "Load")
	{
		b.LoadGame();
		b.Board = b.Board1;
		cin >> b.null;
	}
	if ((start == "Play") || (start == "Load"))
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