#include <iostream>
#include <map>
#include <algorithm>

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
    const size_t len = wayPath.length();

    for (size_t i = 0; i < len; ++i) {
        const uint8_t startIdx = charToIndex(wayPath[i]);

        for (uint8_t j = 0; j < len; ++j) {
            lookUpTable[startIdx][j] = j;
        }

        auto distance = [startIdx, len](uint8_t targetIdx) -> uint8_t {
            return static_cast<uint8_t>(
                (targetIdx > startIdx) ? (targetIdx - startIdx) : (targetIdx + len - startIdx)
            );
        };

        std::sort(lookUpTable[startIdx].begin(), lookUpTable[startIdx].end(),
            [&distance](uint8_t a, uint8_t b) {
                return distance(a) > distance(b);
            }
        );
    }

    return lookUpTable;
}
static constexpr tLookUpTable lookUpTable = createLookUpTable(WAY_PATH);

int main()
{
    std::string_view program = "obovrbrrorbybvborbybobrrbyoryyorbboyrybyyryvbyvoryyboyrbrvoobyrbroryoyobvvyooybbyvorvryvroororoooobbyvyryvboryyvbyvvorrbbryobooovvvyrvbobryyvbrobrrybbryrovbvoorooyrrborbrobrrbyvrryyrooborvrvrvrrrbryroybbrybyorbvyrrrybybrroyborryoyrboobbyybbyyvooryrrbvvborybyrororovyvvroyboybvovovvbrvvvoybbrrryoryrbyrbroboyorboyvvyrvbrvyrorryoovyrbrrobrrooobybbbbbbyoyorryrrovbyybbbyroobbyryroorvbvrrbboyyyrvbobybvybyyrrorbyyyyboyyybvryvoobvybovobrrrovbovrvoyrvvbyobbyorbbrybbyryyvovobororyrvyrrroyyvbyyorrrrrbyyryyoovvrrovobovoyyrobboyobybvryybyybyrbovooyyvrrrbrrybooybrvyyoryyoroyybvyvorvvbyyoyvovbbyrvbovrbyvoyrvbvvooyoryyrrbbbyobovrvvyoyrrbyyrvvbybvyobovbyyvorobrybbrorrbbbrvorvoyyybryrrrrbrobyyyrbbryvvobbbvybvvbrrbbrrrorrvyrbbrrbrrrbvbvbrbbbyvrorvoyovroyyryyvbbyybvoyybbyrobyobrbvbyybyyryrvbyrbrbrbyorybyyorryybrrbrbvyyvbbvyybvyoobyrvbovborbbyoybrrvyyvbyvrborvrbbbryvyryyoyvrvyrvyyrrybrorovovbvvvobooyvrvbyyoyrybrrobbvybvvvbryobboyrbrbyoyvvvboybrbrbbobybyyrbroyvbyvovrvbvbooovovbryobovrrryoryrybrybbvrvyrbvybrbrobobbyovrbbrrbbbryyorrbbvbyyorvvrrbbbborbovvrovvorooorro";
    //std::string_view program = "roygbvroygbvroygbv";
    std::array<size_t, N> availableWayPoints = {0};
    size_t totalWayPoints = program.length();
    
    uint8_t actualIdx = charToIndex('r');
    
    size_t distance = 0;
    for (const char c : program)
    {
        availableWayPoints[charToIndex(c)]++;
    }
    
    while (totalWayPoints--)
    {
        const auto& table = lookUpTable[actualIdx];
        size_t actualDistance = N;
        for (const auto& entry : table)
        {
            if (availableWayPoints[entry] > 0)
            {
                availableWayPoints[entry]--;
                distance += actualDistance;
                actualIdx = entry;
                break;
            }
            actualDistance--;
        }
    }
    
    std::cout << "distance: " << distance << std::endl;
    return 0;
}
