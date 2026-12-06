#include "ofApp.h"
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <exception>

// Distance between two colours
static float getColorDistance(const ofColor& first, const ofColor& second) {

	float red = first.r - second.r;
	float green = first.g - second.g;
	float blue = first.b - second.b;

	return std::sqrt(red * red + green * green + blue * blue);
}

// Read the country details from the JSON data
bool Country::loadFromJson(const ofJson& country) {

	clear();

	if (!country.contains("names") || !country["names"].is_object()) {
		return false;
	}

	countryName = country["names"].value("common", "Unknown");
	officialName = country["names"].value("official", "Unknown");

	capital = "Not available";

	if (country.contains("capitals") &&
		country["capitals"].is_array() &&
		!country["capitals"].empty()) {

		capital = country["capitals"][0].value("name", "Not available");
	}

	population = formatPopulation(country);
	currency = formatCurrencies(country);
	region = formatRegion(country);
	loadFlag(country);
	loadColors(country);

	return true;
}

// Remove the information from the previous search
void Country::clear() {

	countryName = "";
	officialName = "";
	capital = "";
	population = "";
	currency = "";
	region = "";
	flagImage.clear();

	// Go back to the default blue theme
	accentColor = Theme::defaultAccent();
	secondaryColor = Theme::defaultSecondary();
	paletteColors.clear();
	paletteShares.clear();
}

// Main colour of the interface for this country
ofColor Country::getAccentColor() const {

	return accentColor;
}

// Second colour of the interface for this country
ofColor Country::getSecondaryColor() const {

	return secondaryColor;
}

// Draw the result card: flag, names, status and the four information cells
void Country::draw(const Theme& theme, const UiFonts& fonts) const {

	const float cardX = 60;
	const float cardY = 290;
	const float cardWidth = 904;
	const float cardHeight = 440;

	// White card with a soft border in the colour of the flag
	ofFill();
	ofSetColor(theme.accent.getLerped(ofColor(255, 255, 255), 0.7f));
	ofDrawRectRounded(cardX - 1, cardY - 1, cardWidth + 2, cardHeight + 2, 21);

	ofSetColor(255, 255, 255);
	ofDrawRectRounded(cardX, cardY, cardWidth, cardHeight, 20);

	// Flag on the left
	drawFlag(theme, fonts, cardX + 30, cardY + 30, 200, 134);

	// Names, shortened if they do not fit
	const float textX = cardX + 262;
	const float textWidth = cardWidth - 262 - 30;

	ofSetColor(theme.dark);
	fonts.bold34.drawString(fitText(fonts.bold34, countryName, textWidth),
		textX, cardY + 68);

	ofSetColor(theme.muted);
	fonts.regular17.drawString(fitText(fonts.regular17, officialName, textWidth),
		textX, cardY + 102);

	// Green pill that confirms the search worked
	const std::string pillText = "Information found";
	float pillWidth = fonts.bold14.stringWidth(pillText) + 52;

	ofSetColor(220, 245, 228);
	ofDrawRectRounded(textX, cardY + 124, pillWidth, 34, 17);

	ofSetColor(34, 150, 84);
	ofDrawCircle(textX + 20, cardY + 141, 7);

	// Tick inside the circle
	ofSetColor(255, 255, 255);
	ofSetLineWidth(2);
	ofDrawLine(textX + 16.5f, cardY + 141, textX + 19, cardY + 144);
	ofDrawLine(textX + 19, cardY + 144, textX + 24, cardY + 138);
	ofSetLineWidth(1);

	ofSetColor(27, 120, 68);
	fonts.bold14.drawString(pillText, textX + 36, cardY + 146);

	// Divider
	ofSetColor(228, 233, 241);
	ofDrawRectangle(cardX + 30, cardY + 196, cardWidth - 60, 2);

	// Information grid: two columns and two rows
	const float cellWidth = (cardWidth - 60) / 2;
	const float cellHeight = 100;
	const float gridY = cardY + 214;

	for (int i = 0; i < 4; i++) {

		float cellX = cardX + 30 + (i % 2) * cellWidth;
		float cellY = gridY + (i / 2) * cellHeight;

		std::string label;
		std::string value;

		if (i == 0) {
			label = "Capital";
			value = capital;
		} else if (i == 1) {
			label = "Population";
			value = population;
		} else if (i == 2) {
			label = "Currency";
			value = currency;
		} else {
			label = "Region";
			value = region;
		}

		// Round icon background in a light tint of the flag colour
		float iconX = cellX + 34;
		float iconY = cellY + 40;

		ofSetColor(theme.accent.getLerped(ofColor(255, 255, 255), 0.85f));
		ofDrawCircle(iconX, iconY, 32);

		if (i == 0) {
			Icons::drawLandmark(iconX, iconY, theme.icon);
		} else if (i == 1) {
			Icons::drawPeople(iconX, iconY, theme.icon);
		} else if (i == 2) {
			Icons::drawBanknote(iconX, iconY, theme.icon);
		} else {
			Icons::drawGlobe(iconX, iconY, theme.icon);
		}

		// Label and value
		float valueWidth = cellWidth - 90 - 20;

		ofSetColor(theme.muted);
		fonts.regular14.drawString(label, cellX + 84, cellY + 30);

		ofSetColor(theme.dark);
		fonts.bold20.drawString(fitText(fonts.bold20, value, valueWidth),
			cellX + 84, cellY + 62);
	}

	// Stripe with the colours of the flag along the bottom of the card
	drawPaletteStripe(cardX + 30, cardY + cardHeight - 22, cardWidth - 60, 6);
}

// Draw the flag with rounded corners, keeping its proportions
void Country::drawFlag(const Theme& theme, const UiFonts& fonts, float x,
	float y, float boxWidth, float boxHeight) const {

	if (!flagImage.isAllocated()) {

		ofSetColor(235, 240, 246);
		ofDrawRectRounded(x, y, boxWidth, boxHeight, 14);

		ofSetColor(theme.muted);
		fonts.regular14.drawString("Flag not available", x + 28, y + 72);
		return;
	}

	// Fit the image inside the box
	float scale = std::min(boxWidth / flagImage.getWidth(),
		boxHeight / flagImage.getHeight());
	float width = flagImage.getWidth() * scale;
	float height = flagImage.getHeight() * scale;
	float flagX = x + (boxWidth - width) / 2;
	float flagY = y + (boxHeight - height) / 2;

	// Thin outline so white flags are still visible
	ofSetColor(222, 228, 238);
	ofDrawRectRounded(flagX - 1, flagY - 1, width + 2, height + 2, 15);

	ofSetColor(255, 255, 255);
	flagImage.draw(flagX, flagY, width, height);

	// Cover the corners with the card colour to make them round
	Icons::roundCorners(flagX, flagY, width, height, 14, ofColor(255, 255, 255));
}

// Draw one coloured block for each colour of the flag
void Country::drawPaletteStripe(float x, float y, float width,
	float height) const {

	float total = 0;

	for (float share : paletteShares) {
		total += share;
	}

	// Without palette data use the two theme colours
	if (paletteColors.empty() || total <= 0) {

		ofSetColor(accentColor);
		ofDrawRectangle(x, y, width / 2, height);

		ofSetColor(secondaryColor);
		ofDrawRectangle(x + width / 2, y, width / 2, height);

		return;
	}

	float cursor = x;

	for (size_t i = 0; i < paletteColors.size(); i++) {

		float segment = width * paletteShares[i] / total;

		ofSetColor(paletteColors[i]);
		ofDrawRectangle(cursor, y, segment, height);

		cursor += segment;
	}
}

// Convert a hex code such as #BC002D into a colour
bool Country::parseHexColor(const std::string& hex, ofColor& color) const {

	std::string digits = hex;

	// Remove the # symbol
	if (!digits.empty() && digits[0] == '#') {
		digits = digits.substr(1);
	}

	// Expand short codes such as fff
	if (digits.size() == 3) {
		digits = std::string() + digits[0] + digits[0]
			+ digits[1] + digits[1] + digits[2] + digits[2];
	}

	if (digits.size() != 6) {
		return false;
	}

	for (char character : digits) {
		if (!std::isxdigit(static_cast<unsigned char>(character))) {
			return false;
		}
	}

	int red = std::stoi(digits.substr(0, 2), nullptr, 16);
	int green = std::stoi(digits.substr(2, 2), nullptr, 16);
	int blue = std::stoi(digits.substr(4, 2), nullptr, 16);

	color = ofColor(red, green, blue);

	return true;
}

// Read the colours of the flag and choose the theme colours
void Country::loadColors(const ofJson& country) {

	if (!country.contains("flag") ||
		!country["flag"].is_object() ||
		!country["flag"].contains("colors") ||
		!country["flag"]["colors"].is_object()) {
		return;
	}

	const ofJson& colors = country["flag"]["colors"];

	// Read the palette: each colour and the share of the flag it covers
	if (colors.contains("palette") && colors["palette"].is_array()) {

		for (const auto& entry : colors["palette"]) {

			ofColor color;

			if (!entry.is_object() ||
				!entry.contains("hex") ||
				!entry["hex"].is_string() ||
				!parseHexColor(entry["hex"].get<std::string>(), color)) {
				continue;
			}

			float share = 0;

			if (entry.contains("proportion") &&
				entry["proportion"].is_number()) {
				share = entry["proportion"].get<float>();
			}

			paletteColors.push_back(color);
			paletteShares.push_back(share);
		}
	}

	// List the candidate colours from the most to the least important
	std::vector<ofColor> candidates;

	for (const char* key : {"dominant", "prominent"}) {

		ofColor color;

		if (colors.contains(key) &&
			colors[key].is_string() &&
			parseHexColor(colors[key].get<std::string>(), color)) {
			candidates.push_back(color);
		}
	}

	for (const ofColor& color : paletteColors) {
		candidates.push_back(color);
	}

	// The main colour is the first one that is not almost white
	bool accentFound = false;

	for (const ofColor& color : candidates) {

		if (Theme::getLuminance(color) < 225) {
			accentColor = color;
			accentFound = true;
			break;
		}
	}

	if (!accentFound) {
		return;
	}

	// The second colour must look clearly different from the main one
	bool secondaryFound = false;

	for (const ofColor& color : candidates) {

		if (getColorDistance(color, accentColor) > 80 &&
			Theme::getLuminance(color) < 235) {
			secondaryColor = color;
			secondaryFound = true;
			break;
		}
	}

	// Otherwise use a lighter version of the main colour
	if (!secondaryFound) {
		secondaryColor = accentColor.getLerped(ofColor(255, 255, 255), 0.45f);
	}
}

// Download the flag image using the address returned by the API
void Country::loadFlag(const ofJson& country) {

	if (!country.contains("flag") ||
		!country["flag"].is_object() ||
		!country["flag"].contains("url_png") ||
		!country["flag"]["url_png"].is_string()) {
		return;
	}

	std::string flagUrl = country["flag"]["url_png"].get<std::string>();
	ofHttpResponse response = ofLoadURL(flagUrl);

	if (response.status != 200 || !flagImage.load(response.data)) {
		flagImage.clear();
		ofLogWarning() << "Unable to load the flag image.";
	}
}

// Return the population with thousands separators
std::string Country::formatPopulation(const ofJson& country) const {

	if (!country.contains("population") ||
		!country["population"].is_number()) {
		return "Not available";
	}

	std::string digits = ofToString(country["population"].get<long long>());

	for (int i = static_cast<int>(digits.size()) - 3; i > 0; i -= 3) {
		digits.insert(i, ",");
	}

	return digits;
}

// Return all currency names as a single line of text
std::string Country::formatCurrencies(const ofJson& country) const {

	if (!country.contains("currencies") ||
		!(country["currencies"].is_object() ||
		  country["currencies"].is_array())) {
		return "Not available";
	}

	const ofJson& currencies = country["currencies"];
	std::string result;

	for (const auto& entry : currencies.items()) {

		const ofJson& info = entry.value();

		if (!info.is_object()) {
			continue;
		}

		std::string name;

		if (info.contains("name") && info["name"].is_string()) {
			name = info["name"].get<std::string>();
		} else if (currencies.is_object()) {
			name = entry.key();
		}

		if (name.empty()) {
			continue;
		}

		if (!result.empty()) {
			result += ", ";
		}

		result += name;
	}

	return result.empty() ? "Not available" : result;
}

// Return the region and subregion as one text
std::string Country::formatRegion(const ofJson& country) const {

	std::string result;

	for (const char* key : {"region", "subregion"}) {

		if (!country.contains(key)) {
			continue;
		}

		std::string text;

		if (country[key].is_string()) {
			text = country[key].get<std::string>();
		} else if (country[key].is_object() &&
				   country[key].contains("name") &&
				   country[key]["name"].is_string()) {
			text = country[key]["name"].get<std::string>();
		}

		if (text.empty() || text == result) {
			continue;
		}

		if (!result.empty()) {
			result += ", ";
		}

		result += text;
	}

	return result.empty() ? "Not available" : result;
}

// Read the API key without writing it in the source code
bool CountryApi::loadKey() {

	const char* key = std::getenv("REST_COUNTRIES_API_KEY");

	if (key != nullptr) {
		apiKey = key;
	}

	return !apiKey.empty();
}

// Encode spaces and apostrophes for the URL
std::string CountryApi::encodeQuery(const std::string& query) const {

	std::string encoded;

	for (char character : query) {
		if (character == ' ') {
			encoded += "%20";
		} else if (character == '\'') {
			encoded += "%27";
		} else {
			encoded += character;
		}
	}

	return encoded;
}

// Convert an HTTP status code into a clear message
std::string CountryApi::errorMessage(int status) const {

	if (status <= 0) {
		return "Connection failed. Check your internet.";
	} else if (status == 401) {
		return "API authentication failed.";
	} else if (status == 403) {
		return "Access denied. Check your account limits.";
	} else if (status == 404) {
		return "Country not found.";
	} else if (status == 429) {
		return "Too many requests. Please wait.";
	}

	return "Request failed. Status: " + ofToString(status);
}

// Request and process country information
std::string CountryApi::search(const std::string& input, Country& result,
	bool& found) const {

	found = false;
	result.clear();

	// Validate the input and the API key
	std::string query = ofTrim(input);

	if (query.empty()) {
		return "Please enter a country name.";
	}

	if (apiKey.empty()) {
		return "API key not found.";
	}

	try {

		// Search only the country name fields
		std::string url =
			"https://api.restcountries.com/countries/v5/name?limit=100&q="
			+ encodeQuery(query);

		ofHttpRequest request(url, "countrySearch");
		request.headers["Authorization"] = "Bearer " + apiKey;

		ofURLFileLoader loader;
		ofHttpResponse response = loader.handleRequest(request);

		if (response.status != 200) {
			return errorMessage(response.status);
		}

		ofJson json = ofJson::parse(response.data.getText());

		// Check that the response contains countries
		if (!json.contains("data") ||
			!json["data"].contains("objects") ||
			!json["data"]["objects"].is_array() ||
			json["data"]["objects"].empty()) {

			return "Country not found.";
		}

		const ofJson& countries = json["data"]["objects"];
		std::string searchName = ofToLower(query);

		ofJson match;
		bool matchFound = false;

		// Look for an exact common or official name
		for (const auto& item : countries) {

			if (!item.contains("names") || !item["names"].is_object()) {
				continue;
			}

			std::string commonName = item["names"].value("common", "");
			std::string fullName = item["names"].value("official", "");

			if (ofToLower(commonName) == searchName ||
				ofToLower(fullName) == searchName) {

				match = item;
				matchFound = true;
				break;
			}
		}

		// Accept a partial search only if there is one result
		if (!matchFound) {

			if (countries.size() != 1) {
				return "Multiple results found. Enter a more specific name.";
			}

			match = countries[0];
		}

		if (!result.loadFromJson(match)) {
			return "Country information is incomplete.";
		}

		found = true;
		return "Country information found successfully.";

	} catch (const std::exception& error) {

		// Handle unexpected data or processing errors
		result.clear();
		ofLogError() << "Country search failed: " << error.what();
		return "Unable to read country information.";
	}
}

// Configure the application when it starts
void ofApp::setup() {

	ofSetWindowTitle("Country Facts Explorer");
	ofSetVerticalSync(true);

	fontsLoaded = fonts.load();

	if (!fontsLoaded) {
		ofLogError() << "Fonts not found in bin/data/fonts.";
	}

	if (!countryApi.loadKey()) {
		ofLogError() << "API key not found.";
		searchMessage = "API key not found.";
	}

	// Position and size of the search box and button
	searchBox.set(60, 180, 770, 56);
	searchButton.set(844, 180, 120, 56);
}

// Draw the graphical user interface
void ofApp::draw() {

	// Use the colours of the flag when a country is shown
	Theme theme;

	if (countryFound) {
		theme = Theme::fromColors(country.getAccentColor(),
			country.getSecondaryColor());
	} else {
		theme = Theme::fromColors(Theme::defaultAccent(),
			Theme::defaultSecondary());
	}

	ofFill();
	ofBackground(theme.background);

	// Without the fonts nothing can be written, so stop here
	if (!fontsLoaded) {
		ofSetColor(190, 50, 50);
		ofDrawBitmapString("Fonts not found.", 60, 60);
		ofDrawBitmapString("Put Inter-Regular.otf and Inter-Bold.otf in bin/data/fonts", 60, 85);
		ofDrawBitmapString("Then clean (Shift+Cmd+K) and run again.", 60, 110);
		return;
	}

	drawHeader(theme);
	drawSearchBar(theme);
	drawMessage(theme);

	if (countryFound) {
		country.draw(theme, fonts);
	}
}

// Header card with the title of the application
void ofApp::drawHeader(const Theme& theme) {

	ofSetColor(theme.headerCard);
	ofDrawRectRounded(60, 40, 904, 110, 20);

	// Short stripe in the second colour of the flag
	ofSetColor(theme.secondary);
	ofDrawRectRounded(60, 40, 10, 110, 5);

	Icons::drawGlobe(118, 95, theme.icon);

	ofSetColor(theme.dark);
	fonts.bold34.drawString("Discover the world", 160, 92);

	ofSetColor(theme.muted);
	fonts.regular17.drawString("Search any country and explore its key facts.",
		160, 124);
}

// Search field and button
void ofApp::drawSearchBar(const Theme& theme) {

	// White field with a border that takes the colour of the flag
	ofSetColor(theme.accent.getLerped(ofColor(255, 255, 255), 0.55f));
	ofDrawRectRounded(searchBox.x - 1, searchBox.y - 1,
		searchBox.width + 2, searchBox.height + 2, 15);

	ofSetColor(255, 255, 255);
	ofDrawRectRounded(searchBox, 14);

	float textY = searchBox.y + 35;

	if (countryInput.empty()) {
		ofSetColor(140, 150, 170);
		fonts.regular17.drawString("Enter a country name in English, e.g. Ecuador",
			searchBox.x + 24, textY);
	} else {
		ofSetColor(theme.dark);
		fonts.regular17.drawString(countryInput, searchBox.x + 24, textY);
	}

	// Blinking cursor
	if ((ofGetElapsedTimeMillis() / 500) % 2 == 0) {

		float cursorX = searchBox.x + 24;

		if (!countryInput.empty()) {
			cursorX += fonts.regular17.stringWidth(countryInput) + 2;
		}

		ofSetColor(theme.dark);
		ofDrawRectangle(cursorX, searchBox.y + 16, 2, 24);
	}

	// Button with a magnifying glass
	ofSetColor(theme.button);
	ofDrawRectRounded(searchButton, 14);

	Icons::drawSearch(searchButton.x + searchButton.width / 2 - 2,
		searchButton.y + searchButton.height / 2 - 2, theme.buttonIcon);
}

// Show errors and warnings under the search bar
void ofApp::drawMessage(const Theme& theme) {

	// A success message is already shown inside the result card
	if (searchMessage.empty() || countryFound) {
		return;
	}

	ofSetColor(190, 50, 50);
	fonts.regular17.drawString(searchMessage, 64, 272);
}

// Remove the previous result
void ofApp::clearResults() {

	countryFound = false;
	country.clear();
}

// Ask the API class to search for the country
void ofApp::searchCountry() {

	searchMessage = countryApi.search(countryInput, country, countryFound);
}

// Handle keyboard input
void ofApp::keyPressed(int key) {

	// Enter starts the search
	if (key == OF_KEY_RETURN) {
		searchCountry();
		return;
	}

	if (key == OF_KEY_BACKSPACE) {

		if (!countryInput.empty()) {
			countryInput.pop_back();
			searchMessage = "";
			clearResults();
		}

	} else if ((key >= 'a' && key <= 'z') ||
			   (key >= 'A' && key <= 'Z') ||
			   key == ' ' || key == '-' || key == '\'') {

		if (countryInput.size() < 45) {
			countryInput += static_cast<char>(key);
			searchMessage = "";
			clearResults();
		}
	}
}

// Search when the Search button is clicked
void ofApp::mousePressed(int x, int y, int button) {

	if (button == OF_MOUSE_BUTTON_LEFT && searchButton.inside(x, y)) {
		searchCountry();
	}
}
