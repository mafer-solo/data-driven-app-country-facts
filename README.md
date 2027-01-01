# Country Facts
Data Driven App for CodeLab II, built with openFrameworks and C++ in Xcode.
Type a country name in English to see its flag, capital, population, currency and region. The data comes from the REST Countries API (V5).

## Features
- Search by country name (in English), with the Search button or the Enter Key
- Show the flag, official name, capital, population, currency and region
- The interface colours change with the colours of each country's flag
- Clear messages for empty input, country not found, several matches,  connection errors and API errors

## Project structure
- Data Driven App/src: main.cpp, ofApp.h, ofApp.cpp
- Data Driven App/bin/data/fonts: Inter font files and licence

## How to run 
1. Create a new openFrameworks project in Xcode.
2. Replace the files in its 'src' folder with the ones in 'Data Driven App/src.'
3. Copy 'Data Driven App/bin/data/fonts' into the project's bin/data' folder.
4. In Xcode, go to Product > Scheme > Edit Scheme > Run > Arguments and add the environment variable REST_COUNTRIES_API_KEY with your own API Key.
5. Run the project with Cmd+R.
The API Key is not included in this repository. Without it the app shows "API key not found."

## Limitations
- Only English country names work. Spanish names, such as "Japon", return "Country not found."
- The search runs on the main thread, so the window freezes for a moment while it waits for the API
- Accents cannot be typed in the search box

 ## Credits
 - Data: REST Countries API v5
 - Font: Inter, SIL Open Font license (see 'Data Driven App/bin/data/fonts/Inter-License.txt')

### Autor
Maria Fernanda Aragundi Ramos
Second Year of Computer Science at 
Bath Spa University 
