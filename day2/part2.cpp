#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <string_view>

constexpr std::string_view WAY_PATH = "roygbv";
constexpr size_t N = WAY_PATH.size();

using tLookUpTable = std::array<std::array<uint8_t, N>, N>;

constexpr uint8_t charToIndex(char c) {
    const auto pos = WAY_PATH.find(c);
    return (pos != std::string_view::npos) ? static_cast<uint8_t>(pos) : 0;
}

constexpr tLookUpTable createLookUpTable(std::string_view wayPath) {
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

constexpr tLookUpTable lookUpTable = createLookUpTable(WAY_PATH);

constexpr size_t solvePart2(std::string_view program) {
    std::array<size_t, N> availableWayPoints{};
    for (const char c : program) {
        availableWayPoints[charToIndex(c)]++;
    }

    size_t totalWayPoints = program.length();
    uint8_t actualIdx = charToIndex('r');
    size_t distance = 0;

    while (totalWayPoints--) {
        const auto& table = lookUpTable[actualIdx];
        uint8_t actualDistance = N;
        for (const auto& entry : table) {
            if (availableWayPoints[entry] > 0) {
                availableWayPoints[entry]--;
                distance += actualDistance;
                actualIdx = entry;
                break;
            }
            actualDistance--;
        }
    }

    return distance;
}

static_assert(solvePart2("rybryb") == 32);
static_assert(solvePart2("vrvbvg") == 33);
static_assert(solvePart2("groovyyoyo") == 55);
static_assert(solvePart2("roygbvroygbvroygbv") == 103);

constexpr std::string_view PUZZLE_INPUT = "obovrbrrorbybvborbybobrrbyoryyorbboyrybyyryvbyvoryyboyrbrvoobyrbroryoyobvvyooybbyvorvryvroororoooobbyvyryvboryyvbyvvorrbbryobooovvvyrvbobryyvbrobrrybbryrovbvoorooyrrborbrobrrbyvrryyrooborvrvrvrrrbryroybbrybyorbvyrrrybybrroyborryoyrboobbyybbyyvooryrrbvvborybyrororovyvvroyboybvovovvbrvvvoybbrrryoryrbyrbroboyorboyvvyrvbrvyrorryoovyrbrrobrrooobybbbbbbyoyorryrrovbyybbbyroobbyryroorvbvrrbboyyyrvbobybvybyyrrorbyyyyboyyybvryvoobvybovobrrrovbovrvoyrvvbyobbyorbbrybbyryyvovobororyrvyrrroyyvbyyorrrrrbyyryyoovvrrovobovoyyrobboyobybvryybyybyrbovooyyvrrrbrrybooybrvyyoryyoroyybvyvorvvbyyoyvovbbyrvbovrbyvoyrvbvvooyoryyrrbbbyobovrvvyoyrrbyyrvvbybvyobovbyyvorobrybbrorrbbbrvorvoyyybryrrrrbrobyyyrbbryvvobbbvybvvbrrbbrrrorrvyrbbrrbrrrbvbvbrbbbyvrorvoyovroyyryyvbbyybvoyybbyrobyobrbvbyybyyryrvbyrbrbrbyorybyyorryybrrbrbvyyvbbvyybvyoobyrvbovborbbyoybrrvyyvbyvrborvrbbbryvyryyoyvrvyrvyyrrybrorovovbvvvobooyvrvbyyoyrybrrobbvybvvvbryobboyrbrbyoyvvvboybrbrbbobybyyrbroyvbyvovrvbvbooovovbryobovrrryoryrybrybbvrvyrbvybrbrobobbyovrbbrrbbbryyorrbbvbyyorvvrrbbbborbovvrovvorooorro";

constexpr size_t RESULT_PART_2 = solvePart2(PUZZLE_INPUT);
static_assert(RESULT_PART_2 == 6337);

int main() {
    std::cout << "Puzzle Part 2: " << RESULT_PART_2 << '\n';
    return 0;
}
