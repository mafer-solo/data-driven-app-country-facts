#pragma once

#include "ofMain.h"
#include <cmath>
#include <string>
#include <vector>

// Colours used to draw the interface
struct Theme {

	ofColor accent;
	ofColor secondary;
	ofColor background;
	ofColor headerCard;
	ofColor button;
	ofColor buttonIcon;
	ofColor icon;
	ofColor dark = ofColor(28, 50, 92);
	ofColor muted = ofColor(88, 104, 134);

	// Blue theme used before a country has been found
	static ofColor defaultAccent() {
		return ofColor(58, 98, 160);
	}

	static ofColor defaultSecondary() {
		return ofColor(90, 130, 180);
	}

	// Perceived brightness of a colour, from 0 (black) to 255 (white)
	static float getLuminance(const ofColor& color) {
		return 0.299f * color.r + 0.587f * color.g + 0.114f * color.b;
	}

	// White or dark text, whichever is easier to read on a colour
	static ofColor getTextColorFor(const ofColor& background) {

		if (getLuminance(background) < 140) {
			return ofColor(255, 255, 255);
		}

		return ofColor(20, 30, 50);
	}

	// Build every colour of the interface from the two colours of a flag
	static Theme fromColors(const ofColor& accent, const ofColor& secondary) {

		Theme theme;
		ofColor white(255, 255, 255);

		theme.accent = accent;
		theme.secondary = secondary;

		// Very light tints of the main colour
		theme.background = white.getLerped(accent, 0.05f);
		theme.headerCard = white.getLerped(accent, 0.12f);

		// The search button uses the main colour
		theme.button = accent;
		theme.buttonIcon = getTextColorFor(accent);

		// Icons use the darker of the two colours so they show on white
		ofColor icon = accent;

		if (getLuminance(secondary) < getLuminance(accent)) {
			icon = secondary;
		}

		if (getLuminance(icon) > 150) {
			icon = icon.getLerped(ofColor(0, 0, 0), 0.5f);
		}

		theme.icon = icon;

		return theme;
	}
};

// Fonts used by the interface, loaded from bin/data/fonts
struct UiFonts {

	ofTrueTypeFont regular14;
	ofTrueTypeFont regular17;
	ofTrueTypeFont regular20;
	ofTrueTypeFont bold14;
	ofTrueTypeFont bold20;
	ofTrueTypeFont bold34;

	// Load every font and report whether all of them were found
	bool load() {

		const std::string regular = "fonts/Inter-Regular.otf";
		const std::string bold = "fonts/Inter-Bold.otf";

		bool allLoaded = true;

		allLoaded = regular14.load(regular, 14, true, true) && allLoaded;
		allLoaded = regular17.load(regular, 17, true, true) && allLoaded;
		allLoaded = regular20.load(regular, 20, true, true) && allLoaded;
		allLoaded = bold14.load(bold, 14, true, true) && allLoaded;
		allLoaded = bold20.load(bold, 20, true, true) && allLoaded;
		allLoaded = bold34.load(bold, 34, true, true) && allLoaded;

		return allLoaded;
	}
};

// Shorten a text with "..." so that it fits inside a given width
inline std::string fitText(const ofTrueTypeFont& font, std::string text,
	float maxWidth) {

	if (font.stringWidth(text) <= maxWidth) {
		return text;
	}

	while (!text.empty() && font.stringWidth(text + "...") > maxWidth) {

		// Remove one whole character, including accented ones
		while (!text.empty()) {

			unsigned char last = static_cast<unsigned char>(text.back());
			text.pop_back();

			if ((last & 0xC0) != 0x80) {
				break;
			}
		}
	}

	return text + "...";
}

// Simple icons drawn with shapes, so no image files are needed
namespace Icons {

	// Draw part of a circle as an open line (angles in radians)
	inline void drawArc(float centerX, float centerY, float radius,
		float startAngle, float endAngle) {

		ofNoFill();
		ofBeginShape();

		for (int i = 0; i <= 16; i++) {
			float angle = startAngle + (endAngle - startAngle) * i / 16.0f;
			ofVertex(centerX + radius * std::cos(angle),
					 centerY + radius * std::sin(angle));
		}

		ofEndShape(false);
	}

	// Magnifying glass for the search button
	inline void drawSearch(float x, float y, const ofColor& color) {

		ofSetColor(color);
		ofSetLineWidth(3);
		ofNoFill();

		ofDrawCircle(x - 3, y - 3, 8);
		ofDrawLine(x + 3, y + 3, x + 10, y + 10);

		ofSetLineWidth(1);
		ofFill();
	}

	// Building with columns for the capital city
	inline void drawLandmark(float x, float y, const ofColor& color) {

		ofSetColor(color);
		ofSetLineWidth(2);
		ofNoFill();

		ofDrawTriangle(x - 13, y - 3, x, y - 13, x + 13, y - 3);

		for (int i = 0; i < 4; i++) {
			float columnX = x - 9 + i * 6;
			ofDrawLine(columnX, y - 1, columnX, y + 8);
		}

		ofDrawLine(x - 13, y + 11, x + 13, y + 11);

		ofSetLineWidth(1);
		ofFill();
	}

	// Two people for the population
	inline void drawPeople(float x, float y, const ofColor& color) {

		const float pi = 3.14159265f;

		ofSetColor(color);
		ofSetLineWidth(2);
		ofNoFill();

		// First person
		ofDrawCircle(x - 6, y - 7, 4.5f);
		drawArc(x - 6, y + 9, 9, pi, 2 * pi);

		// Second person, a little smaller
		ofDrawCircle(x + 8, y - 5, 3.5f);
		drawArc(x + 8, y + 8, 7, pi * 1.15f, pi * 1.9f);

		ofSetLineWidth(1);
		ofFill();
	}

	// Banknote for the currency
	inline void drawBanknote(float x, float y, const ofColor& color) {

		ofSetColor(color);
		ofSetLineWidth(2);
		ofNoFill();

		ofDrawRectRounded(x - 13, y - 8, 26, 16, 3);
		ofDrawCircle(x, y, 3.5f);

		ofFill();
		ofDrawCircle(x - 9, y, 1.2f);
		ofDrawCircle(x + 9, y, 1.2f);

		ofSetLineWidth(1);
	}

	// Globe for the region
	inline void drawGlobe(float x, float y, const ofColor& color) {

		ofSetColor(color);
		ofSetLineWidth(2);
		ofNoFill();

		ofDrawCircle(x, y, 11);
		ofDrawEllipse(x, y, 10, 22);
		ofDrawLine(x - 11, y, x + 11, y);
		ofDrawLine(x - 9.5f, y - 5.5f, x + 9.5f, y - 5.5f);
		ofDrawLine(x - 9.5f, y + 5.5f, x + 9.5f, y + 5.5f);

		ofSetLineWidth(1);
		ofFill();
	}

	// Fill the space outside a rounded corner, to round the corner of an image
	inline void fillCorner(float cornerX, float cornerY, float centerX,
		float centerY, float radius, float startAngle) {

		const float quarter = 1.57079633f;

		ofFill();
		ofBeginShape();
		ofVertex(cornerX, cornerY);

		for (int i = 0; i <= 12; i++) {
			float angle = startAngle + quarter * i / 12.0f;
			ofVertex(centerX + radius * std::cos(angle),
					 centerY + radius * std::sin(angle));
		}

		ofEndShape(true);
	}

	// Round the four corners of a rectangle by covering them with a colour
	inline void roundCorners(float x, float y, float width, float height,
		float radius, const ofColor& coverColor) {

		const float pi = 3.14159265f;

		ofSetColor(coverColor);
		fillCorner(x, y, x + radius, y + radius, radius, pi);
		fillCorner(x + width, y, x + width - radius, y + radius,
				   radius, pi * 1.5f);
		fillCorner(x + width, y + height, x + width - radius,
				   y + height - radius, radius, 0);
		fillCorner(x, y + height, x + radius, y + height - radius,
				   radius, pi * 0.5f);
	}
}

// Stores and formats the information of one country
class Country {

public:

	// Fill the object using one country from the API response
	bool loadFromJson(const ofJson& country);

	// Remove all stored information
	void clear();

	// Draw the flag, the names and the information of the country
	void draw(const Theme& theme, const UiFonts& fonts) const;

	// Colours taken from the flag, used to theme the whole interface
	ofColor getAccentColor() const;
	ofColor getSecondaryColor() const;

private:

	// Country details
	std::string countryName;
	std::string officialName;
	std::string capital;
	std::string population;
	std::string currency;
	std::string region;
	ofImage flagImage;

	// Colours of the flag and the share of the flag each one covers
	ofColor accentColor = Theme::defaultAccent();
	ofColor secondaryColor = Theme::defaultSecondary();
	std::vector<ofColor> paletteColors;
	std::vector<float> paletteShares;

	void loadFlag(const ofJson& country);
	void loadColors(const ofJson& country);
	bool parseHexColor(const std::string& hex, ofColor& color) const;
	void drawFlag(const Theme& theme, const UiFonts& fonts, float x, float y,
		float boxWidth, float boxHeight) const;
	void drawPaletteStripe(float x, float y, float width, float height) const;
	std::string formatPopulation(const ofJson& country) const;
	std::string formatCurrencies(const ofJson& country) const;
	std::string formatRegion(const ofJson& country) const;
};

// Handles communication with the REST Countries API
class CountryApi {

public:

	// Read the API key from the environment variable
	bool loadKey();

	// Search for a country and return a message for the user.
	// found is true only when result contains valid information.
	std::string search(const std::string& input, Country& result, bool& found) const;

private:

	std::string apiKey;

	std::string encodeQuery(const std::string& query) const;
	std::string errorMessage(int status) const;
};

// Main application: draws the interface and handles the user input
class ofApp : public ofBaseApp {

public:

	void setup() override;
	void draw() override;
	void keyPressed(int key) override;
	void mousePressed(int x, int y, int button) override;

private:

	void searchCountry();
	void clearResults();
	void drawHeader(const Theme& theme);
	void drawSearchBar(const Theme& theme);
	void drawMessage(const Theme& theme);

	CountryApi countryApi;
	Country country;
	UiFonts fonts;

	std::string countryInput;
	std::string searchMessage;
	bool countryFound = false;
	bool fontsLoaded = false;

	ofRectangle searchBox;
	ofRectangle searchButton;
};
