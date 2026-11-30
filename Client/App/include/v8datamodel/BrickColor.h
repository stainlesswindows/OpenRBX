#ifndef V8DATAMODEL_BRICKCOLOR_H
#define V8DATAMODEL_BRICKCOLOR_H

#include <G3D/Color3.h>
#include <G3D/Color3uint8.h>
#include <G3D/Color4.h>
#include <G3D/Color4uint8.h>
#include <string>
#include <vector>

namespace RBX {

class BrickColor
{
public:
	class BrickMap;

	enum Number
	{
		lego_1 = 1,
		lego_2 = 2,
		lego_3 = 3,
		lego_5 = 5,
		lego_6 = 6,
		lego_9 = 9,
		lego_11 = 11,
		lego_12 = 12,
		lego_18 = 18,
		lego_21 = 21,
		lego_22 = 22,
		lego_23 = 23,
		lego_24 = 24,
		lego_25 = 25,
		lego_26 = 26,
		lego_27 = 27,
		lego_28 = 28,
		lego_29 = 29,
		lego_36 = 36,
		lego_37 = 37,
		lego_38 = 38,
		lego_39 = 39,
		lego_40 = 40,
		lego_41 = 41,
		lego_42 = 42,
		lego_43 = 43,
		lego_44 = 44,
		lego_45 = 45,
		lego_47 = 47,
		lego_48 = 48,
		lego_49 = 49,
		lego_50 = 50,
		lego_100 = 100,
		lego_101 = 101,
		lego_102 = 102,
		lego_103 = 103,
		lego_104 = 104,
		lego_105 = 105,
		lego_106 = 106,
		lego_107 = 107,
		lego_108 = 108,
		lego_110 = 110,
		lego_111 = 111,
		lego_112 = 112,
		lego_113 = 113,
		lego_115 = 115,
		lego_116 = 116,
		lego_118 = 118,
		lego_119 = 119,
		lego_120 = 120,
		lego_121 = 121,
		lego_123 = 123,
		lego_124 = 124,
		lego_125 = 125,
		lego_126 = 126,
		lego_127 = 127,
		lego_128 = 128,
		lego_131 = 131,
		lego_133 = 133,
		lego_134 = 134,
		lego_135 = 135,
		lego_136 = 136,
		lego_137 = 137,
		lego_138 = 138,
		lego_140 = 140,
		lego_141 = 141,
		lego_143 = 143,
		lego_145 = 145,
		lego_146 = 146,
		lego_147 = 147,
		lego_148 = 148,
		lego_149 = 149,
		lego_150 = 150,
		lego_151 = 151,
		lego_153 = 153,
		lego_154 = 154,
		lego_157 = 157,
		lego_158 = 158,
		lego_168 = 168,
		lego_176 = 176,
		lego_178 = 178,
		lego_179 = 179,
		lego_180 = 180,
		lego_190 = 190,
		lego_191 = 191,
		lego_192 = 192,
		lego_193 = 193,
		lego_194 = 194,
		lego_195 = 195,
		lego_196 = 196,
		lego_198 = 198,
		lego_199 = 199,
		lego_200 = 200,
		lego_208 = 208,
		lego_209 = 209,
		lego_210 = 210,
		lego_211 = 211,
		lego_212 = 212,
		lego_213 = 213,
		lego_216 = 216,
		lego_217 = 217,
		lego_218 = 218,
		lego_219 = 219,
		lego_220 = 220,
		lego_221 = 221,
		lego_222 = 222,
		lego_223 = 223,
		lego_224 = 224,
		lego_225 = 225,
		lego_226 = 226,
		lego_232 = 232,
		lego_268 = 268,
		brick_301 = 301,
		brick_302 = 302,
		brick_303 = 303,
		brick_304 = 304,
		brick_305 = 305,
		brick_306 = 306,
		brick_307 = 307,
		brick_308 = 308,
		brick_309 = 309,
		brick_310 = 310,
		brick_311 = 311,
		brick_312 = 312,
		brick_313 = 313,
		brick_314 = 314,
		brick_315 = 315,
		brick_316 = 316,
		brick_317 = 317,
		brick_318 = 318,
		brick_319 = 319,
		brick_320 = 320,
		brick_321 = 321,
		brick_322 = 322,
		brick_323 = 323,
		brick_324 = 324,
		brick_325 = 325,
		//brick_326 = 326,
		brick_327 = 327,
		brick_328 = 328,
		brick_329 = 329,
		brick_330 = 330,
		brick_331 = 331,
		brick_332 = 332,
		brick_333 = 333,
		brick_334 = 334,
		brick_335 = 335,
		brick_336 = 336,
		brick_337 = 337,
		brick_338 = 338,
		brick_339 = 339,
		brick_340 = 340,
		brick_341 = 341,
		brick_342 = 342,
		brick_343 = 343,
		brick_344 = 344,
		brick_345 = 345,
		brick_346 = 346,
		brick_347 = 347,
		brick_348 = 348,
		brick_349 = 349,
		brick_350 = 350,
		brick_351 = 351,
		brick_352 = 352,
		brick_353 = 353,
		brick_354 = 354,
		brick_355 = 355,
		brick_356 = 356,
		brick_357 = 357,
		brick_358 = 358,
		brick_359 = 359,
		brick_360 = 360,
		brick_361 = 361,
		brick_362 = 362,
		brick_363 = 363,
		brick_364 = 364,
		brick_365 = 365,
		roblox_1001 = 1001,
		roblox_1002 = 1002,
		roblox_1003 = 1003,
		roblox_1004 = 1004,
		roblox_1005 = 1005,
		roblox_1006 = 1006,
		roblox_1007 = 1007,
		roblox_1008 = 1008,
		roblox_1009 = 1009,
		roblox_1010 = 1010,
		roblox_1011 = 1011,
		roblox_1012 = 1012,
		roblox_1013 = 1013,
		roblox_1014 = 1014,
		roblox_1015 = 1015,
		roblox_1016 = 1016,
		roblox_1017 = 1017,
		roblox_1018 = 1018,
		roblox_1019 = 1019,
		roblox_1020 = 1020,
		roblox_1021 = 1021,
		roblox_1022 = 1022,
		roblox_1023 = 1023,
		roblox_1024 = 1024,
		roblox_1025 = 1025,
		roblox_1026 = 1026,
		roblox_1027 = 1027,
		roblox_1028 = 1028,
		roblox_1029 = 1029,
		roblox_1030 = 1030,
		roblox_1031 = 1031,
		roblox_1032 = 1032		
	};

	Number number;

	using Colors = std::vector<BrickColor>;

	static const Colors& colorPalette();
	static const Colors& allColors();

	unsigned int getClosestPaletteIndex() const;

	static const unsigned int paletteSize;
	static const unsigned int paletteSizeMSB;

	BrickColor(Number number) : number(number) {}
	BrickColor() : number(lego_194) {}
	BrickColor(int number);

	static BrickColor closest(G3D::Color3uint8 color);
	static BrickColor closest(G3D::Color4uint8 color);
	static BrickColor closest(G3D::Color3 color);
	static BrickColor closest(G3D::Color4 color);

	static BrickColor parse(const char* name);

	static BrickColor random();

	static BrickColor legoWhite() { return BrickColor(lego_1); }
	static BrickColor legoGray() { return BrickColor(lego_194); }
	static BrickColor legoDarkGray() { return BrickColor(lego_199); }
	static BrickColor legoBlack() { return BrickColor(lego_26); }
	static BrickColor legoRed() { return BrickColor(lego_21); }
	static BrickColor legoYellow() { return BrickColor(lego_24); }
	static BrickColor legoGreen() { return BrickColor(lego_28); }
	static BrickColor baseplateGreen();
	static BrickColor legoBlue() { return BrickColor(lego_23); }
	static BrickColor defaultColor();

	BrickColor& operator=(const BrickColor& other) = default;

	G3D::Color4uint8 color4uint8() const;
	G3D::Color3uint8 color3uint8() const;
	G3D::Color4 color4() const;
	G3D::Color3 color3() const;

	const std::string& name() const;

	int asInt() const { return number; }

	bool operator==(const BrickColor& other) const { return number == other.number; }

	bool operator!=(const BrickColor& other) const { return number != other.number; }

	bool operator>(const BrickColor& other) const { return number > other.number; }

	bool operator<(const BrickColor& other) const { return number < other.number; }
};

} // namespace RBX

#endif // V8DATAMODEL_BRICKCOLOR_H
