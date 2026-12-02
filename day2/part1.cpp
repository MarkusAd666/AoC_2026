#include <iostream>
#include <map>

constexpr std::string_view WAY_PATH = "roygbv";
constexpr size_t N = WAY_PATH.size();

using tLookUpTable = std::array<std::array<uint8_t, N>, N>;

constexpr uint8_t charToIndex(char c) {
    const auto pos = WAY_PATH.find(c);
    return (pos != std::string_view::npos) ? static_cast<uint8_t>(pos) : 0;
}

static constexpr tLookUpTable createLookUpTable(std::string_view wayPath)
{
    tLookUpTable lookUpTable{};
    
    for (size_t i = 0; i < wayPath.length(); ++i) {
        const uint8_t idxC = charToIndex(wayPath[i]);
        for (const char d : wayPath) {
            const uint8_t idxD = charToIndex(d);
            const auto foundPos = wayPath.find(d, i);
            lookUpTable[idxC][idxD] = static_cast<uint8_t>(
                (foundPos != std::string_view::npos && foundPos - i != 0) 
                ? (foundPos - i) 
                : (wayPath.find(d) + wayPath.length() - i)
            );
        }
    }
    return lookUpTable;
}

static constexpr tLookUpTable lookUpTable = createLookUpTable(WAY_PATH);

int main()
{
    std::string_view program = "obovrbrrorbybvborbybobrrbyoryyorbboyrybyyryvbyvoryyboyrbrvoobyrbroryoyobvvyooybbyvorvryvroororoooobbyvyryvboryyvbyvvorrbbryobooovvvyrvbobryyvbrobrrybbryrovbvoorooyrrborbrobrrbyvrryyrooborvrvrvrrrbryroybbrybyorbvyrrrybybrroyborryoyrboobbyybbyyvooryrrbvvborybyrororovyvvroyboybvovovvbrvvvoybbrrryoryrbyrbroboyorboyvvyrvbrvyrorryoovyrbrrobrrooobybbbbbbyoyorryrrovbyybbbyroobbyryroorvbvrrbboyyyrvbobybvybyyrrorbyyyyboyyybvryvoobvybovobrrrovbovrvoyrvvbyobbyorbbrybbyryyvovobororyrvyrrroyyvbyyorrrrrbyyryyoovvrrovobovoyyrobboyobybvryybyybyrbovooyyvrrrbrrybooybrvyyoryyoroyybvyvorvvbyyoyvovbbyrvbovrbyvoyrvbvvooyoryyrrbbbyobovrvvyoyrrbyyrvvbybvyobovbyyvorobrybbrorrbbbrvorvoyyybryrrrrbrobyyyrbbryvvobbbvybvvbrrbbrrrorrvyrbbrrbrrrbvbvbrbbbyvrorvoyovroyyryyvbbyybvoyybbyrobyobrbvbyybyyryrvbyrbrbrbyorybyyorryybrrbrbvyyvbbvyybvyoobyrvbovborbbyoybrrvyyvbyvrborvrbbbryvyryyoyvrvyrvyyrrybrorovovbvvvobooyvrvbyyoyrybrrobbvybvvvbryobboyrbrbyoyvvvboybrbrbbobybyyrbroyvbyvovrvbvbooovovbryobovrrryoryrybrybbvrvyrbvybrbrobobbyovrbbrrbbbryyorrbbvbyyorvvrrbbbborbovvrovvorooorro";
    uint8_t actualIdx = charToIndex('r');
    
    size_t distance = 0;
    for (const char c : program)
    {
        const uint8_t nextIdx = charToIndex(c);
        distance += lookUpTable[actualIdx][nextIdx];
        actualIdx = nextIdx;
    }
    
    std::cout << "distance: " << distance << std::endl;
    return 0;
}
