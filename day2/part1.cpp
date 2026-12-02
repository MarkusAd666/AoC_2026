#include <iostream>
#include <map>

typedef std::map<char, size_t> tLookUpTableEntry;
typedef std::map<char, tLookUpTableEntry> tLookUpTable;

static constexpr tLookUpTable createLookUpTable(const std::string& wayPath)
{
    tLookUpTable lookUpTable;
    size_t i = 0;
    for(const char& c : wayPath) {
        tLookUpTableEntry entry;
        for(const char& d : wayPath) {
            const auto foundPos = wayPath.find(d, i);
            entry[d] = foundPos != std::string::npos && foundPos -i != 0 ? foundPos - i : wayPath.find(d) + wayPath.length() - i;
        }
        lookUpTable[c] = entry;
        i++;
    }
    return lookUpTable;
}

static tLookUpTable lookUpTable = createLookUpTable("roygbv");

int main()
{
    std::string program = "obovrbrrorbybvborbybobrrbyoryyorbboyrybyyryvbyvoryyboyrbrvoobyrbroryoyobvvyooybbyvorvryvroororoooobbyvyryvboryyvbyvvorrbbryobooovvvyrvbobryyvbrobrrybbryrovbvoorooyrrborbrobrrbyvrryyrooborvrvrvrrrbryroybbrybyorbvyrrrybybrroyborryoyrboobbyybbyyvooryrrbvvborybyrororovyvvroyboybvovovvbrvvvoybbrrryoryrbyrbroboyorboyvvyrvbrvyrorryoovyrbrrobrrooobybbbbbbyoyorryrrovbyybbbyroobbyryroorvbvrrbboyyyrvbobybvybyyrrorbyyyyboyyybvryvoobvybovobrrrovbovrvoyrvvbyobbyorbbrybbyryyvovobororyrvyrrroyyvbyyorrrrrbyyryyoovvrrovobovoyyrobboyobybvryybyybyrbovooyyvrrrbrrybooybrvyyoryyoroyybvyvorvvbyyoyvovbbyrvbovrbyvoyrvbvvooyoryyrrbbbyobovrvvyoyrrbyyrvvbybvyobovbyyvorobrybbrorrbbbrvorvoyyybryrrrrbrobyyyrbbryvvobbbvybvvbrrbbrrrorrvyrbbrrbrrrbvbvbrbbbyvrorvoyovroyyryyvbbyybvoyybbyrobyobrbvbyybyyryrvbyrbrbrbyorybyyorryybrrbrbvyyvbbvyybvyoobyrvbovborbbyoybrrvyyvbyvrborvrbbbryvyryyoyvrvyrvyyrrybrorovovbvvvobooyvrvbyyoyrybrrobbvybvvvbryobboyrbrbyoyvvvboybrbrbbobybyyrbroyvbyvovrvbvbooovovbryobovrrryoryrybrybbvrvyrbvybrbrobobbyovrbbrrbbbryyorrbbvbyyorvvrrbbbborbovvrovvorooorro";
    //std::string program = "vvvvvv";
    char actualPos = 'r';
    
    size_t distance = 0;
    for (const char& c : program)
    {
        distance += lookUpTable[actualPos][c];
        actualPos = c;
    }
    
    std::cout<<"distance: " << distance << std::endl;
    return 0;
}
