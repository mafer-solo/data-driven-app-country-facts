#include "ofMain.h"
#include "ofApp.h"

int main() {

	// Configure the application window
	ofGLFWWindowSettings settings;
	settings.setSize(1024, 768);
	settings.windowMode = OF_WINDOW;

	// Create the window and attach the Country Facts application
	auto window = ofCreateWindow(settings);
	ofRunApp(window, std::make_shared<ofApp>());

	// Start the main loop
	ofRunMainLoop();
}
