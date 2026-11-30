#include "v8datamodel/BrickColor.h"

#include <G3D/g3dmath.h>
#include <cmath>
#include <map>

namespace RBX {

class BrickColor::BrickMap
{
public:
	Colors allColors;
	Colors colorPalette;
	std::map<BrickColor::Number, G3D::Color4uint8> map1;
	std::map<BrickColor::Number, G3D::Color4> map2;
	std::map<BrickColor::Number, std::string> map3;
	std::map<BrickColor::Number, int> paletteMap;

	static BrickMap& singleton();

private:
	void insert(Number number, unsigned char r, unsigned char g, unsigned char b, std::string name);
	void insertPaletteItem(Number number);
	void generatePaletteMap();
	void generatePaletteMap(Number number);

	BrickMap();
};

void BrickColor::BrickMap::generatePaletteMap(Number number)
{
	float closestDistance = 10000.0f;
	int match = 0;

	G3D::Color4 c = map2[number];

	std::vector<BrickColor>::iterator iter = colorPalette.begin();
	std::vector<BrickColor>::iterator end = colorPalette.end();

	while (iter != end) {
		if (iter->number == number) {
			match = iter - colorPalette.begin();
			break;
		}

		G3D::Color3 p(map2[iter->number]);
		float distance = fabs(c.r - p.r);
		distance += fabs(c.g - p.g);
		distance += fabs(c.b - p.b);

		if (distance < closestDistance) {
			match = iter - colorPalette.begin();

			if (distance == 0.0f) {
				break;
			}

			closestDistance = distance;
		}

		++iter;
	}

	paletteMap[number] = match;
}

void BrickColor::BrickMap::generatePaletteMap()
{
	std::vector<BrickColor>::iterator iter = allColors.begin();
	std::vector<BrickColor>::iterator end = allColors.end();

	while (iter != end) {
		generatePaletteMap(iter->number);
		++iter;
	}
}

void BrickColor::BrickMap::insert(Number number, unsigned char r, unsigned char g, unsigned char b, std::string name)
{
	G3D::Color4uint8 c;
	c.r = r;
	c.g = g;
	c.b = b;

	allColors.push_back(BrickColor(number));

	map1.insert(std::pair<Number, G3D::Color4uint8>(number, c));

	std::pair<Number, G3D::Color4> p2(number, c);
	map2.insert(p2);

	std::pair<Number, std::string> p3(number, name);
	map3.insert(p3);
}

BrickColor::BrickMap::BrickMap()
{
	insert(lego_1, 242, 243, 242, "White");
	insert(lego_2, 161, 165, 162, "Grey");
	insert(lego_3, 249, 233, 153, "Light yellow");
	insert(lego_5, 215, 197, 153, "Brick yellow");
	insert(lego_6, 194, 218, 184, "Light green (Mint)");
	insert(lego_9, 232, 186, 199, "Light reddish violet");
	insert(lego_11, 128, 187, 219, "Pastel Blue");
	insert(lego_12, 203, 132, 66, "Light orange brown");
	insert(lego_18, 204, 142, 104, "Nougat");
	insert(lego_21, 196, 40, 27, "Bright red");
	insert(lego_22, 196, 112, 160, "Med. reddish violet");
	insert(lego_23, 13, 105, 171, "Bright blue");
	insert(lego_24, 245, 205, 47, "Bright yellow");
	insert(lego_25, 98, 71, 50, "Earth orange");
	insert(lego_26, 27, 42, 52, "Black");
	insert(lego_27, 109, 110, 108, "Dark grey");
	insert(lego_28, 40, 127, 70, "Dark green");
	insert(lego_29, 161, 196, 139, "Medium green");
	insert(lego_36, 243, 207, 155, "Lig. Yellowich orange");
	insert(lego_37, 75, 151, 74, "Bright green");
	insert(lego_38, 160, 95, 52, "Dark orange");
	insert(lego_39, 193, 202, 222, "Light bluish violet");
	insert(lego_40, 236, 236, 236, "Transparent");
	insert(lego_41, 205, 84, 75, "Tr. Red");
	insert(lego_42, 193, 223, 240, "Tr. Lg blue");
	insert(lego_43, 123, 182, 232, "Tr. Blue");
	insert(lego_44, 247, 241, 141, "Tr. Yellow");
	insert(lego_45, 180, 210, 227, "Light blue");
	insert(lego_47, 217, 133, 108, "Tr. Flu. Reddish orange");
	insert(lego_48, 132, 182, 141, "Tr. Green");
	insert(lego_49, 248, 241, 132, "Tr. Flu. Green");
	insert(lego_50, 236, 232, 222, "Phosph. White");
	insert(lego_100, 238, 196, 182, "Light red");
	insert(lego_101, 218, 134, 121, "Medium red");
	insert(lego_102, 110, 153, 201, "Medium blue");
	insert(lego_103, 199, 193, 183, "Light grey");
	insert(lego_104, 107, 50, 123, "Bright violet");
	insert(lego_105, 226, 155, 63, "Br. yellowish orange");
	insert(lego_106, 218, 133, 64, "Bright orange");
	insert(lego_107, 0, 143, 155, "Bright bluish green");
	insert(lego_108, 104, 92, 67, "Earth yellow");
	insert(lego_110, 67, 84, 147, "Bright bluish violet");
	insert(lego_111, 191, 183, 177, "Tr. Brown");
	insert(lego_112, 104, 116, 172, "Medium bluish violet");
	insert(lego_113, 228, 173, 200, "Tr. Medi. reddish violet");
	insert(lego_115, 199, 210, 60, "Med. yellowish green");
	insert(lego_116, 85, 165, 175, "Med. bluish green");
	insert(lego_118, 183, 215, 213, "Light bluish green");
	insert(lego_119, 164, 189, 70, "Br. yellowish green");
	insert(lego_120, 217, 228, 167, "Lig. yellowish green");
	insert(lego_121, 231, 172, 88, "Med. yellowish orange");
	insert(lego_123, 211, 111, 76, "Br. reddish orange");
	insert(lego_124, 146, 57, 120, "Bright reddish violet");
	insert(lego_125, 234, 184, 145, "Light orange");
	insert(lego_126, 165, 165, 203, "Tr. Bright bluish violet");
	insert(lego_127, 220, 188, 129, "Gold");
	insert(lego_128, 174, 122, 89, "Dark nougat");
	insert(lego_131, 156, 163, 168, "Silver");
	insert(lego_133, 213, 115, 61, "Neon orange");
	insert(lego_134, 216, 221, 86, "Neon green");
	insert(lego_135, 116, 134, 156, "Sand blue");
	insert(lego_136, 135, 124, 144, "Sand violet");
	insert(lego_137, 224, 152, 100, "Medium orange");
	insert(lego_138, 149, 138, 115, "Sand yellow");
	insert(lego_140, 32, 58, 86, "Earth blue");
	insert(lego_141, 39, 70, 44, "Earth green");
	insert(lego_143, 207, 226, 247, "Tr. Flu. Blue");
	insert(lego_145, 121, 136, 161, "Sand blue metallic");
	insert(lego_146, 149, 142, 163, "Sand violet metallic");
	insert(lego_147, 147, 135, 103, "Sand yellow metallic");
	insert(lego_148, 87, 88, 87, "Dark grey metallic");
	insert(lego_149, 22, 29, 50, "Black metallic");
	insert(lego_150, 171, 173, 172, "Light grey metallic");
	insert(lego_151, 120, 144, 129, "Sand green");
	insert(lego_153, 149, 121, 118, "Sand red");
	insert(lego_154, 123, 46, 47, "Dark red");
	insert(lego_157, 255, 246, 123, "Tr. Flu. Yellow");
	insert(lego_158, 225, 164, 194, "Tr. Flu. Red");
	insert(lego_168, 117, 108, 98, "Gun metallic");
	insert(lego_176, 151, 105, 91, "Red flip/flop");
	insert(lego_178, 180, 132, 85, "Yellow flip/flop");
	insert(lego_179, 137, 135, 136, "Silver flip/flop");
	insert(lego_180, 215, 169, 75, "Curry");
	insert(lego_190, 249, 214, 46, "Fire Yellow");
	insert(lego_191, 232, 171, 45, "Flame yellowish orange");
	insert(lego_192, 105, 64, 39, "Reddish brown");
	insert(lego_193, 207, 96, 36, "Flame reddish orange");
	insert(lego_194, 163, 162, 164, "Medium stone grey");
	insert(lego_195, 70, 103, 164, "Royal blue");
	insert(lego_196, 35, 71, 139, "Dark Royal blue");
	insert(lego_198, 142, 66, 133, "Bright reddish lilac");
	insert(lego_199, 99, 95, 97, "Dark stone grey");
	insert(lego_200, 130, 138, 93, "Lemon metalic");
	insert(lego_208, 229, 228, 222, "Light stone grey");
	insert(lego_209, 176, 142, 68, "Dark Curry");
	insert(lego_210, 112, 149, 120, "Faded green");
	insert(lego_211, 121, 181, 181, "Turquoise");
	insert(lego_212, 159, 195, 233, "Light Royal blue");
	insert(lego_213, 108, 129, 183, "Medium Royal blue");
	insert(lego_216, 143, 76, 42, "Rust");
	insert(lego_217, 124, 92, 69, "Brown");
	insert(lego_218, 150, 112, 159, "Reddish lilac");
	insert(lego_219, 107, 98, 155, "Lilac");
	insert(lego_220, 167, 169, 206, "Light lilac");
	insert(lego_221, 205, 98, 152, "Bright purple");
	insert(lego_222, 228, 173, 200, "Light purple");
	insert(lego_223, 220, 144, 149, "Light pink");
	insert(lego_224, 240, 213, 160, "Light brick yellow");
	insert(lego_225, 235, 184, 127, "Warm yellowish orange");
	insert(lego_226, 253, 234, 140, "Cool yellow");
	insert(lego_232, 125, 187, 221, "Dove blue");
	insert(lego_268, 52, 43, 117, "Medium lilac");

	insert(brick_301, 80,109,84, "Slime green");
	insert(brick_302, 91,93,105, "Smoky grey");
	insert(brick_303, 0,16,176, "Dark blue");
	insert(brick_304, 44,101,29, "Parsley green");
	insert(brick_305, 82,124,174, "Steel blue");
	insert(brick_306, 51,88,130, "Storm blue");
	insert(brick_307, 16,42,220, "Lapis");
	insert(brick_308, 61,21,133, "Dark indigo");
	insert(brick_309, 52,142,64, "Sea green");
	insert(brick_310, 91,154,76, "Shamrock");
	insert(brick_311, 159,161,172, "Fossil");
	insert(brick_312, 89,34,89, "Mulberry");
	insert(brick_313, 31,128,29, "Forest green");
	insert(brick_314, 159,173,192, "Cadet blue");
	insert(brick_315, 9,137,207, "Electric blue");
	insert(brick_316, 123,0,123, "Eggplant");
	insert(brick_317, 124,156,107, "Moss");
	insert(brick_318, 138,171,133, "Artichoke");
	insert(brick_319, 185,196,177, "Sage green");
	insert(brick_320, 202,203,209, "Ghost grey");
	insert(brick_321, 167,94,155, "Lilac");
	insert(brick_322, 123,47,123, "Plum");
	insert(brick_323, 148,190,129, "Olivine");
	insert(brick_324, 168,189,153, "Laurel green");
	insert(brick_325, 223,223,222, "Quill grey");
	//insert(brick_326, 218,220,225, "Iron");
	insert(brick_327, 151,0,0, "Crimson");
	insert(brick_328, 177,229,166, "Mint");
	insert(brick_329, 152,194,219, "Baby blue");
	insert(brick_330, 255,152,220, "Carnation pink");
	insert(brick_331, 255,89,89, "Persimmon");
	insert(brick_332, 117,0,0, "Maroon");
	insert(brick_333, 239,184,56, "Gold");
	insert(brick_334, 248,217,109, "Daisy orange");
	insert(brick_335, 231,231,236, "Pearl");
	insert(brick_336, 199,212,228, "Fog");
	insert(brick_337, 255,148,148, "Salmon");
	insert(brick_338, 190,104,98, "Terra Cotta");
	insert(brick_339, 86,36,36, "Cocoa");
	insert(brick_340, 241,231,199, "Wheat");
	insert(brick_341, 254,243,187, "Buttermilk");
	insert(brick_342, 224,178,208, "Mauve");
	insert(brick_343, 212,144,189, "Sunrise");
	insert(brick_344, 150,85,85, "Tawny");
	insert(brick_345, 143,76,42, "Rust");
	insert(brick_346, 211,190,150, "Cashmere");
	insert(brick_347, 226,220,188, "Khaki");
	insert(brick_348, 237,234,234, "Lily white");
	insert(brick_349, 233,218,218, "Seashell");
	insert(brick_350, 136,62,62, "Burgundy");
	insert(brick_351, 188,155,93, "Cork");
	insert(brick_352, 199,172,120, "Burlap");
	insert(brick_353, 202,191,163, "Beige");
	insert(brick_354, 187,179,178, "Oyster");
	insert(brick_355, 108,88,75, "Pine Cone");
	insert(brick_356, 160,132,79, "Fawn brown");
	insert(brick_357, 149,137,136, "Hurricane grey");
	insert(brick_358, 171,168,158, "Cloudy grey");
	insert(brick_359, 175,148,131, "Linen");
	insert(brick_360, 150,103,102, "Copper");
	insert(brick_361, 86,66,54, "Dirt brown");
	insert(brick_362, 126,104,63, "Bronze");
	insert(brick_363, 105,102,92, "Flint");
	insert(brick_364, 90,76,66, "Dark taupe");
	insert(brick_365, 106,57,9, "Burnt Sienna");

	insert(roblox_1001, 248, 248, 248, "Institutional white");
	insert(roblox_1002, 205, 205, 205, "Mid gray");
	insert(roblox_1003, 17, 17, 17, "Really black");
	insert(roblox_1004, 255, 0, 0, "Really red");
	insert(roblox_1005, 255, 175, 0, "Deep orange");
	insert(roblox_1006, 180, 128, 255, "Alder");
	insert(roblox_1007, 163, 75, 75, "Dusty Rose");
	insert(roblox_1008, 193, 190, 66, "Olive");
	insert(roblox_1009, 255, 255, 0, "New Yeller");
	insert(roblox_1010, 0, 0, 255, "Really blue");
	insert(roblox_1011, 0, 32, 96, "Navy blue");
	insert(roblox_1012, 33, 84, 185, "Deep blue");
	insert(roblox_1013, 4, 175, 236, "Cyan");
	insert(roblox_1014, 170, 85, 0, "CGA brown");
	insert(roblox_1015, 170, 0, 170, "Magenta");
	insert(roblox_1016, 255, 102, 204, "Pink");
	insert(roblox_1017, 255, 175, 0, "Deep orange");
	insert(roblox_1018, 18, 238, 212, "Teal");
	insert(roblox_1019, 0, 255, 255, "Toothpaste");
	insert(roblox_1020, 0, 255, 0, "Lime green");
	insert(roblox_1021, 58, 125, 21, "Camo");
	insert(roblox_1022, 127, 142, 100, "Grime");
	insert(roblox_1023, 140, 91, 159, "Lavender");
	insert(roblox_1024, 175, 221, 255, "Pastel light blue");
	insert(roblox_1025, 255, 201, 201, "Pastel orange");
	insert(roblox_1026, 177, 167, 255, "Pastel violet");
	insert(roblox_1027, 159, 243, 233, "Pastel blue-green");
	insert(roblox_1028, 204, 255, 204, "Pastel green");
	insert(roblox_1029, 255, 255, 204, "Pastel yellow");
	insert(roblox_1030, 255, 204, 153, "Pastel brown");
	insert(roblox_1031, 98, 37, 209, "Royal purple");
	insert(roblox_1032, 255, 0, 191, "Hot pink");	

	colorPalette.push_back(BrickColor(lego_1));
	colorPalette.push_back(BrickColor(lego_2));
	colorPalette.push_back(BrickColor(lego_3));
	colorPalette.push_back(BrickColor(lego_5));
	colorPalette.push_back(BrickColor(lego_6));
	colorPalette.push_back(BrickColor(lego_9));
	colorPalette.push_back(BrickColor(lego_11));
	colorPalette.push_back(BrickColor(lego_12));
	colorPalette.push_back(BrickColor(lego_18));
	colorPalette.push_back(BrickColor(lego_21));
	colorPalette.push_back(BrickColor(lego_22));
	colorPalette.push_back(BrickColor(lego_23));
	colorPalette.push_back(BrickColor(lego_24));
	colorPalette.push_back(BrickColor(lego_25));
	colorPalette.push_back(BrickColor(lego_26));
	colorPalette.push_back(BrickColor(lego_27));
	colorPalette.push_back(BrickColor(lego_28));
	colorPalette.push_back(BrickColor(lego_29));
	colorPalette.push_back(BrickColor(lego_36));
	colorPalette.push_back(BrickColor(lego_37));
	colorPalette.push_back(BrickColor(lego_38));
	colorPalette.push_back(BrickColor(lego_39));
	colorPalette.push_back(BrickColor(lego_40));
	colorPalette.push_back(BrickColor(lego_41));
	colorPalette.push_back(BrickColor(lego_42));
	colorPalette.push_back(BrickColor(lego_43));
	colorPalette.push_back(BrickColor(lego_44));
	colorPalette.push_back(BrickColor(lego_45));
	colorPalette.push_back(BrickColor(lego_47));
	colorPalette.push_back(BrickColor(lego_48));
	colorPalette.push_back(BrickColor(lego_49));
	colorPalette.push_back(BrickColor(lego_50));
	colorPalette.push_back(BrickColor(lego_100));
	colorPalette.push_back(BrickColor(lego_101));
	colorPalette.push_back(BrickColor(lego_102));
	colorPalette.push_back(BrickColor(lego_103));
	colorPalette.push_back(BrickColor(lego_104));
	colorPalette.push_back(BrickColor(lego_105));
	colorPalette.push_back(BrickColor(lego_106));
	colorPalette.push_back(BrickColor(lego_107));
	colorPalette.push_back(BrickColor(lego_108));
	colorPalette.push_back(BrickColor(lego_110));
	colorPalette.push_back(BrickColor(lego_111));
	colorPalette.push_back(BrickColor(lego_112));
	colorPalette.push_back(BrickColor(lego_113));
	colorPalette.push_back(BrickColor(lego_115));
	colorPalette.push_back(BrickColor(lego_116));
	colorPalette.push_back(BrickColor(lego_118));
	colorPalette.push_back(BrickColor(lego_119));
	colorPalette.push_back(BrickColor(lego_120));
	colorPalette.push_back(BrickColor(lego_121));
	colorPalette.push_back(BrickColor(lego_123));
	colorPalette.push_back(BrickColor(lego_124));
	colorPalette.push_back(BrickColor(lego_125));
	colorPalette.push_back(BrickColor(lego_126));
	colorPalette.push_back(BrickColor(lego_127));
	colorPalette.push_back(BrickColor(lego_128));
	colorPalette.push_back(BrickColor(lego_131));
	colorPalette.push_back(BrickColor(lego_133));
	colorPalette.push_back(BrickColor(lego_134));
	colorPalette.push_back(BrickColor(lego_135));
	colorPalette.push_back(BrickColor(lego_136));
	colorPalette.push_back(BrickColor(lego_137));
	colorPalette.push_back(BrickColor(lego_138));
	colorPalette.push_back(BrickColor(lego_140));
	colorPalette.push_back(BrickColor(lego_141));
	colorPalette.push_back(BrickColor(lego_143));
	colorPalette.push_back(BrickColor(lego_145));
	colorPalette.push_back(BrickColor(lego_146));
	colorPalette.push_back(BrickColor(lego_147));
	colorPalette.push_back(BrickColor(lego_148));
	colorPalette.push_back(BrickColor(lego_149));
	colorPalette.push_back(BrickColor(lego_150));
	colorPalette.push_back(BrickColor(lego_151));
	colorPalette.push_back(BrickColor(lego_153));
	colorPalette.push_back(BrickColor(lego_154));
	colorPalette.push_back(BrickColor(lego_157));
	colorPalette.push_back(BrickColor(lego_158));
	colorPalette.push_back(BrickColor(lego_168));
	colorPalette.push_back(BrickColor(lego_176));
	colorPalette.push_back(BrickColor(lego_178));
	colorPalette.push_back(BrickColor(lego_179));
	colorPalette.push_back(BrickColor(lego_180));
	colorPalette.push_back(BrickColor(lego_190));
	colorPalette.push_back(BrickColor(lego_191));
	colorPalette.push_back(BrickColor(lego_192));
	colorPalette.push_back(BrickColor(lego_193));
	colorPalette.push_back(BrickColor(lego_194));
	colorPalette.push_back(BrickColor(lego_195));
	colorPalette.push_back(BrickColor(lego_196));
	colorPalette.push_back(BrickColor(lego_198));
	colorPalette.push_back(BrickColor(lego_199));
	colorPalette.push_back(BrickColor(lego_200));
	colorPalette.push_back(BrickColor(lego_208));
	colorPalette.push_back(BrickColor(lego_209));
	colorPalette.push_back(BrickColor(lego_210));
	colorPalette.push_back(BrickColor(lego_211));
	colorPalette.push_back(BrickColor(lego_212));
	colorPalette.push_back(BrickColor(lego_213));
	colorPalette.push_back(BrickColor(lego_216));
	colorPalette.push_back(BrickColor(lego_217));
	colorPalette.push_back(BrickColor(lego_218));
	colorPalette.push_back(BrickColor(lego_219));
	colorPalette.push_back(BrickColor(lego_220));
	colorPalette.push_back(BrickColor(lego_221));
	colorPalette.push_back(BrickColor(lego_222));
	colorPalette.push_back(BrickColor(lego_223));
	colorPalette.push_back(BrickColor(lego_224));
	colorPalette.push_back(BrickColor(lego_225));
	colorPalette.push_back(BrickColor(lego_226));
	colorPalette.push_back(BrickColor(lego_232));
	colorPalette.push_back(BrickColor(lego_268));
	
	colorPalette.push_back(BrickColor(brick_301));
	colorPalette.push_back(BrickColor(brick_302));
	colorPalette.push_back(BrickColor(brick_303));
	colorPalette.push_back(BrickColor(brick_304));
	colorPalette.push_back(BrickColor(brick_305));
	colorPalette.push_back(BrickColor(brick_306));
	colorPalette.push_back(BrickColor(brick_307));
	colorPalette.push_back(BrickColor(brick_308));
	colorPalette.push_back(BrickColor(brick_309));
	colorPalette.push_back(BrickColor(brick_310));
	colorPalette.push_back(BrickColor(brick_311));
	colorPalette.push_back(BrickColor(brick_312));
	colorPalette.push_back(BrickColor(brick_313));
	colorPalette.push_back(BrickColor(brick_314));
	colorPalette.push_back(BrickColor(brick_315));
	colorPalette.push_back(BrickColor(brick_316));
	colorPalette.push_back(BrickColor(brick_317));
	colorPalette.push_back(BrickColor(brick_318));
	colorPalette.push_back(BrickColor(brick_319));
	colorPalette.push_back(BrickColor(brick_320));
	colorPalette.push_back(BrickColor(brick_321));
	colorPalette.push_back(BrickColor(brick_322));
	colorPalette.push_back(BrickColor(brick_323));
	colorPalette.push_back(BrickColor(brick_324));
	colorPalette.push_back(BrickColor(brick_325));
	//colorPalette.push_back(BrickColor(brick_326));
	colorPalette.push_back(BrickColor(brick_327));
	colorPalette.push_back(BrickColor(brick_328));
	colorPalette.push_back(BrickColor(brick_329));
	colorPalette.push_back(BrickColor(brick_330));
	colorPalette.push_back(BrickColor(brick_331));
	colorPalette.push_back(BrickColor(brick_332));
	colorPalette.push_back(BrickColor(brick_333));
	colorPalette.push_back(BrickColor(brick_334));
	colorPalette.push_back(BrickColor(brick_335));
	colorPalette.push_back(BrickColor(brick_336));
	colorPalette.push_back(BrickColor(brick_337));
	colorPalette.push_back(BrickColor(brick_338));
	colorPalette.push_back(BrickColor(brick_339));
	colorPalette.push_back(BrickColor(brick_340));
	colorPalette.push_back(BrickColor(brick_341));
	colorPalette.push_back(BrickColor(brick_342));
	colorPalette.push_back(BrickColor(brick_343));
	colorPalette.push_back(BrickColor(brick_344));
	colorPalette.push_back(BrickColor(brick_345));
	colorPalette.push_back(BrickColor(brick_346));
	colorPalette.push_back(BrickColor(brick_347));
	colorPalette.push_back(BrickColor(brick_348));
	colorPalette.push_back(BrickColor(brick_349));
	colorPalette.push_back(BrickColor(brick_350));
	colorPalette.push_back(BrickColor(brick_351));
	colorPalette.push_back(BrickColor(brick_352));
	colorPalette.push_back(BrickColor(brick_353));
	colorPalette.push_back(BrickColor(brick_354));
	colorPalette.push_back(BrickColor(brick_355));
	colorPalette.push_back(BrickColor(brick_356));
	colorPalette.push_back(BrickColor(brick_357));
	colorPalette.push_back(BrickColor(brick_358));
	colorPalette.push_back(BrickColor(brick_359));
	colorPalette.push_back(BrickColor(brick_360));
	colorPalette.push_back(BrickColor(brick_361));
	colorPalette.push_back(BrickColor(brick_362));
	colorPalette.push_back(BrickColor(brick_363));
	colorPalette.push_back(BrickColor(brick_364));
	colorPalette.push_back(BrickColor(brick_365));
	
	colorPalette.push_back(BrickColor(roblox_1001));
	colorPalette.push_back(BrickColor(roblox_1002));
	colorPalette.push_back(BrickColor(roblox_1003));
	colorPalette.push_back(BrickColor(roblox_1004));
	colorPalette.push_back(BrickColor(roblox_1005));
	colorPalette.push_back(BrickColor(roblox_1006));
	colorPalette.push_back(BrickColor(roblox_1007));
	colorPalette.push_back(BrickColor(roblox_1008));
	colorPalette.push_back(BrickColor(roblox_1009));
	colorPalette.push_back(BrickColor(roblox_1010));
	colorPalette.push_back(BrickColor(roblox_1011));
	colorPalette.push_back(BrickColor(roblox_1012));
	colorPalette.push_back(BrickColor(roblox_1013));
	colorPalette.push_back(BrickColor(roblox_1014));
	colorPalette.push_back(BrickColor(roblox_1015));
	colorPalette.push_back(BrickColor(roblox_1016));
	colorPalette.push_back(BrickColor(roblox_1017));
	colorPalette.push_back(BrickColor(roblox_1018));
	colorPalette.push_back(BrickColor(roblox_1019));
	colorPalette.push_back(BrickColor(roblox_1020));
	colorPalette.push_back(BrickColor(roblox_1021));
	colorPalette.push_back(BrickColor(roblox_1022));
	colorPalette.push_back(BrickColor(roblox_1023));
	colorPalette.push_back(BrickColor(roblox_1024));
	colorPalette.push_back(BrickColor(roblox_1025));
	colorPalette.push_back(BrickColor(roblox_1026));
	colorPalette.push_back(BrickColor(roblox_1027));
	colorPalette.push_back(BrickColor(roblox_1028));
	colorPalette.push_back(BrickColor(roblox_1029));
	colorPalette.push_back(BrickColor(roblox_1030));
	colorPalette.push_back(BrickColor(roblox_1031));
	colorPalette.push_back(BrickColor(roblox_1032));

	generatePaletteMap();
}

BrickColor::BrickMap& BrickColor::BrickMap::singleton()
{
	static BrickMap s;
	return s;
}

const BrickColor::Colors& BrickColor::colorPalette()
{
	return BrickMap::singleton().colorPalette;
}

unsigned int BrickColor::getClosestPaletteIndex() const
{
	return BrickMap::singleton().paletteMap[number];
}

BrickColor BrickColor::parse(const char* name)
{
	std::map<Number, std::string>::const_iterator iter = BrickMap::singleton().map3.begin();
	std::map<Number, std::string>::const_iterator end = BrickMap::singleton().map3.end();

	for (; iter != end; ++iter) {
		if (iter->second == name) {
			return BrickColor(iter->first);
		}
	}

	return BrickColor();
}

BrickColor BrickColor::closest(G3D::Color4uint8 color)
{
	int closestDistance = 10000;
	Number result = lego_194;

	std::map<Number, G3D::Color4uint8>::const_iterator iter = BrickMap::singleton().map1.begin();
	std::map<Number, G3D::Color4uint8>::const_iterator end = BrickMap::singleton().map1.end();

	while (iter != end) {
		int distance = abs(iter->second.r - color.r);
		distance += abs(iter->second.g - color.g);
		distance += abs(iter->second.b - color.b);

		if (distance < closestDistance) {
			result = iter->first;

			if (distance == 0) {
				break;
			}

			closestDistance = distance;
		}

		++iter;
	}

	return BrickColor(result);
}

BrickColor BrickColor::random()
{
	int i = G3D::iRandom(0, BrickMap::singleton().colorPalette.size() - 1);
	return BrickMap::singleton().colorPalette[i];
}

BrickColor BrickColor::closest(G3D::Color4 color)
{
	float closestDistance = 10000.0f;
	Number result = lego_194;

	std::map<Number, G3D::Color4>::const_iterator iter = BrickMap::singleton().map2.begin();
	std::map<Number, G3D::Color4>::const_iterator end = BrickMap::singleton().map2.end();

	while (iter != end) {
		float distance = fabs(iter->second.r - color.r);
		distance += fabs(iter->second.g - color.g);
		distance += fabs(iter->second.b - color.b);

		if (distance < closestDistance) {
			result = iter->first;

			if (distance == 0.0f) {
				break;
			}

			closestDistance = distance;
		}

		++iter;
	}

	return BrickColor(result);
}

BrickColor::BrickColor(int number)
{
	std::map<Number, G3D::Color4uint8>::iterator result = BrickMap::singleton().map1.find((Number) number);
	if (result != BrickMap::singleton().map1.end()) {
		this->number = result->first;
	}
	else {
		this->number = lego_194;
	}
}

G3D::Color4uint8 BrickColor::color4uint8() const
{
	return BrickMap::singleton().map1.find(number)->second;
}

G3D::Color3uint8 BrickColor::color3uint8() const
{
	G3D::Color4uint8 color = BrickMap::singleton().map1.find(number)->second;
	return *reinterpret_cast<const G3D::Color3uint8*>(&color);
}

const std::string& BrickColor::name() const
{
	return BrickMap::singleton().map3.find(number)->second;
}

G3D::Color4 BrickColor::color4() const
{
	return BrickMap::singleton().map2.find(number)->second;
}

G3D::Color3 BrickColor::color3() const
{
	return G3D::Color3(color4());
}

BrickColor BrickColor::closest(G3D::Color3uint8 color)
{
	return closest(G3D::Color4uint8(color, 0));
}

BrickColor BrickColor::closest(G3D::Color3 color)
{
	G3D::Color4 c4;
	c4.r = color.r;
	c4.g = color.g;
	c4.b = color.b;
	return closest(c4);
}

} // namespace RBX
