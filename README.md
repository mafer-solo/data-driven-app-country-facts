# Country Facts
Data Driven App for CodeLab II, build with openFrameworks and C++ in Xcode.
Type a country name in English to see its flag, capital, population, currency and region. The  Fdata comes from the REST Country v5 API.

## Features
- Search by country name (English), with the Search button or the Enter Key
- Show flag, official name, capital, population. currency and region
- Interface colours change with the colours of each country's flag
- Clear messages for empty input, country not found, connection and API errors

## Project structure
- Data Driven App/src: main.cpp, ofApp.h, ofApp.cpp
- Data Driven App/bin/data/fonts: Inter font files and license

## How to run 
1. Create a new openFrameworks project in Xcode.
2. Replace the files in its src folder with the one in Data Driven App/src.
3. Copy Data Driven App/bin/data/fonts into the project's bin/data folder.
4. In Xcode, go to Product > Scheme > Edit Scheme > Run > Arguments and add the environment variable REST_COUNTRIES_API_KEY with your own API Key.
5. Run the project with Cmd+R.
The API Key is not included in this repository.

 ## Credits
 - Data: REST Countries API v5
 - Font: Inter, SIL Open Font license (see Data Driven App/bin/data/fonts/Inter-License.txt)

### Autor
Maria Fernanda Aragundi Ramos
Second Year of Computer Science at 
Bath Spa University 
