#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include <spdlog/spdlog.h>

#include "mahjong/mahjong.hpp"

namespace
{
using TileCounts = std::array<int, 34>;

struct Scenario
{
    std::string_view name;
    TileCounts counts;
};

struct SimulationResult
{
    std::uint64_t wins = 0;
    std::uint64_t trials_with_overfull_initial_hand = 0;
    std::uint64_t overfull_initial_copies = 0;
    std::uint64_t trials_with_fifth_copy_discard = 0;
    std::uint64_t fifth_copy_discards = 0;
    std::array<std::uint64_t, mahjong::Yaku::Length> yaku_counts{};
};

struct Interval
{
    double low;
    double high;
};

std::uint64_t parse_uint64(const std::string_view text, const char *option)
{
    std::uint64_t value = 0;
    const char *begin = text.data();
    const char *end = begin + text.size();
    const auto [ptr, error] = std::from_chars(begin, end, value);
    if (error != std::errc{} || ptr != end) {
        throw std::invalid_argument(std::string("invalid value for ") + option);
    }
    return value;
}

int parse_int(const std::string_view text, const char *option)
{
    int value = 0;
    const char *begin = text.data();
    const char *end = begin + text.size();
    const auto [ptr, error] = std::from_chars(begin, end, value);
    if (error != std::errc{} || ptr != end) {
        throw std::invalid_argument(std::string("invalid value for ") + option);
    }
    return value;
}

std::uint64_t splitmix64(std::uint64_t value)
{
    value += UINT64_C(0x9e3779b97f4a7c15);
    value = (value ^ (value >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);
    value = (value ^ (value >> 27)) * UINT64_C(0x94d049bb133111eb);
    return value ^ (value >> 31);
}

std::uint64_t bounded_random(std::mt19937_64 &random, const std::uint64_t bound)
{
    const std::uint64_t threshold = (std::uint64_t{0} - bound) % bound;
    for (;;) {
        const std::uint64_t value = random();
        if (value >= threshold) {
            return value % bound;
        }
    }
}

std::vector<Scenario> make_scenarios()
{
    TileCounts standard{};
    standard.fill(4);

    TileCounts no_souzu = standard;
    for (int tile = mahjong::Tile::Souzu1; tile <= mahjong::Tile::Souzu9; ++tile) {
        no_souzu[tile] = 0;
    }

    TileCounts doubled_honors = standard;
    for (int tile = mahjong::Tile::East; tile <= mahjong::Tile::RedDragon; ++tile) {
        doubled_honors[tile] = 8;
    }

    TileCounts extra_green_dragons = standard;
    extra_green_dragons[mahjong::Tile::GreenDragon] = 22;

    return {{"baseline", standard}, {"A", no_souzu}, {"B", doubled_honors},
            {"C", extra_green_dragons}};
}

std::vector<int> make_deck(const TileCounts &counts)
{
    std::vector<int> deck;
    for (int tile = 0; tile < static_cast<int>(counts.size()); ++tile) {
        deck.insert(deck.end(), counts[tile], tile);
    }
    return deck;
}

int total_tiles(const TileCounts &counts)
{
    int total = 0;
    for (int count : counts) {
        total += count;
    }
    return total;
}

Interval wilson_interval(const std::uint64_t successes, const std::uint64_t trials)
{
    constexpr double z = 1.959963984540054;
    const double n = static_cast<double>(trials);
    const double p = static_cast<double>(successes) / n;
    const double z2 = z * z;
    const double denominator = 1.0 + z2 / n;
    const double center = (p + z2 / (2.0 * n)) / denominator;
    const double radius =
        z * std::sqrt(p * (1.0 - p) / n + z2 / (4.0 * n * n)) / denominator;
    return {center - radius, center + radius};
}

SimulationResult simulate(const Scenario &scenario, const std::uint64_t trials,
                          const std::uint64_t seed, const int max_turns)
{
    std::vector<int> deck = make_deck(scenario.counts);
    const int draws_per_trial = 13 + max_turns;
    if (static_cast<int>(deck.size()) < draws_per_trial) {
        throw std::invalid_argument("tile composition has fewer than 13 + turns tiles");
    }

    std::mt19937_64 random(seed);
    SimulationResult result;

    mahjong::TableConfig table_config;
    table_config.rule_flags = mahjong::RuleFlag::Default;
    table_config.game_mode = mahjong::GameMode::Yonma;

    mahjong::RoundState round;
    round.round_wind = mahjong::Tile::East;
    round.round_number = 1;
    round.honba = 0;

    mahjong::TableState table;
    table.kyotaku = 0;

    for (std::uint64_t trial = 0; trial < trials; ++trial) {
        for (int i = 0; i < draws_per_trial; ++i) {
            const auto offset = static_cast<std::size_t>(i);
            const auto selected = offset + static_cast<std::size_t>(
                                              bounded_random(random, deck.size() - offset));
            std::swap(deck[offset], deck[selected]);
        }

        mahjong::Hand hand{};
        for (int i = 0; i < 13; ++i) {
            const int tile = deck[i];
            ++hand[tile];
        }
        bool overfull_initial_hand = false;
        for (int tile = 0; tile < 34; ++tile) {
            if (hand[tile] > 4) {
                overfull_initial_hand = true;
                result.overfull_initial_copies += hand[tile] - 4;
            }
        }
        if (overfull_initial_hand) {
            ++result.trials_with_overfull_initial_hand;
        }

        bool riichi = false;
        bool had_fifth_copy_discard = false;
        for (int turn = 0; turn < max_turns; ++turn) {
            const int drawn_tile = deck[13 + turn];
            ++hand[drawn_tile];

            int overflow_tile = -1;
            for (int tile = 0; tile < 34; ++tile) {
                if (hand[tile] > 4) {
                    overflow_tile = tile;
                    break;
                }
            }

            int discard_tile = -1;
            int post_draw_shanten = 0;
            if (overflow_tile >= 0) {
                // No winning hand may contain five copies. Remove one excess copy;
                // repeat on later turns if the deal contains more than one excess.
                discard_tile = overflow_tile;
                had_fifth_copy_discard = true;
                ++result.fifth_copy_discards;
            }
            else {
                const auto [type, shanten, unnecessary] =
                    mahjong::UnnecessaryTileCalculator::calc(
                        hand, 0, mahjong::ShantenFlag::All, mahjong::GameMode::Yonma);

                if (shanten == -1) {
                    mahjong::PlayerState player;
                    player.hand = hand;
                    player.seat_wind = mahjong::Tile::East;
                    const int win_flag = mahjong::WinFlag::Tsumo |
                                         (riichi ? mahjong::WinFlag::Riichi : 0);
                    const auto score = mahjong::ScoreCalculator::calc_fast(
                        table_config, round, table, player, drawn_tile, win_flag,
                        type);
                    if (!score.success) {
                        throw std::runtime_error(
                            "ScoreCalculator rejected a complete self-drawn hand: " +
                            score.err_msg);
                    }

                    ++result.wins;
                    mahjong::YakuFlags yaku = mahjong::Yaku::None;
                    for (const auto &entry : score.yaku_list) {
                        yaku |= entry.yaku;
                    }
                    // The scoring engine suppresses ordinary yaku in yakuman results;
                    // tsumo and a declared riichi still occurred in those trials.
                    yaku |= mahjong::Yaku::Tsumo;
                    if (riichi) {
                        yaku |= mahjong::Yaku::Riichi;
                    }
                    for (int yaku_index = 0; yaku_index < mahjong::Yaku::Length;
                         ++yaku_index) {
                        const auto flag = mahjong::YakuFlags{1} << yaku_index;
                        if (yaku & flag) {
                            ++result.yaku_counts[yaku_index];
                        }
                    }
                    break;
                }

                if (riichi) {
                    discard_tile = drawn_tile;
                }
                else {
                    post_draw_shanten = shanten;
                    for (int tile = 0; tile < 34; ++tile) {
                        if (hand[tile] > 0 && (unnecessary & (INT64_C(1) << tile))) {
                            discard_tile = tile;
                            break;
                        }
                    }
                    if (discard_tile < 0) {
                        throw std::runtime_error(
                            "UnnecessaryTileCalculator returned no legal discard");
                    }
                }
            }

            --hand[discard_tile];
            if (!riichi) {
                if (overflow_tile >= 0) {
                    bool still_overfull = false;
                    for (int tile = 0; tile < 34; ++tile) {
                        still_overfull |= hand[tile] > 4;
                    }
                    if (still_overfull) {
                        continue;
                    }
                    post_draw_shanten = std::get<1>(mahjong::ShantenCalculator::calc(
                        hand, 0, mahjong::ShantenFlag::All, mahjong::GameMode::Yonma));
                }
                if (post_draw_shanten == 0) {
                    riichi = true;
                }
            }
        }

        if (had_fifth_copy_discard) {
            ++result.trials_with_fifth_copy_discard;
        }
    }

    return result;
}

void print_usage()
{
    std::cout << "Usage: sample_win_probability_simulation [--trials N] [--seed N] "
                 "[--turns N]\n"
                 "Defaults: --trials 100000 --seed 20270102 --turns 18\n";
}
} // namespace

int main(int argc, char *argv[])
{
    try {
        spdlog::set_level(spdlog::level::warn);
        std::uint64_t trials = 100000;
        std::uint64_t seed = 20270102;
        int turns = 18;
        for (int i = 1; i < argc; ++i) {
            const std::string_view option(argv[i]);
            if (option == "--help" || option == "-h") {
                print_usage();
                return 0;
            }
            if (i + 1 == argc) {
                throw std::invalid_argument("missing value after option");
            }
            const std::string_view value(argv[++i]);
            if (option == "--trials") {
                trials = parse_uint64(value, "--trials");
            }
            else if (option == "--seed") {
                seed = parse_uint64(value, "--seed");
            }
            else if (option == "--turns") {
                turns = parse_int(value, "--turns");
            }
            else {
                throw std::invalid_argument("unknown option: " + std::string(option));
            }
        }
        if (trials == 0 || turns < 1 || turns > 18) {
            throw std::invalid_argument("trials must be positive and turns must be 1..18");
        }

        std::cout << "seed," << seed << '\n';
        std::cout << "trials," << trials << '\n';
        std::cout << "turns," << turns << '\n';
        std::cout << "scenario,tiles,wins,win_probability_pct,ci95_low_pct,ci95_high_pct,"
                     "trials_with_overfull_initial_hand,overfull_initial_copies,"
                     "trials_with_fifth_copy_discard,fifth_copy_discards,"
                     "fifth_trial_ci95_low_pct,fifth_trial_ci95_high_pct\n";

        const auto scenarios = make_scenarios();
        std::vector<SimulationResult> results;
        results.reserve(scenarios.size());
        for (std::size_t i = 0; i < scenarios.size(); ++i) {
            const auto scenario_seed = splitmix64(seed + static_cast<std::uint64_t>(i));
            results.push_back(simulate(scenarios[i], trials, scenario_seed, turns));
            const auto &result = results.back();
            const auto interval = wilson_interval(result.wins, trials);
            const auto fifth_interval =
                wilson_interval(result.trials_with_fifth_copy_discard, trials);
            std::cout << scenarios[i].name << ',' << total_tiles(scenarios[i].counts) << ','
                      << result.wins << ',' << std::fixed << std::setprecision(6)
                      << (100.0 * static_cast<double>(result.wins) / trials) << ','
                      << (100.0 * interval.low) << ',' << (100.0 * interval.high) << ','
                      << result.trials_with_overfull_initial_hand << ','
                      << result.overfull_initial_copies << ','
                      << result.trials_with_fifth_copy_discard << ','
                      << result.fifth_copy_discards << ',' << (100.0 * fifth_interval.low)
                      << ',' << (100.0 * fifth_interval.high) << '\n';
        }

        std::cout << "role,scenario,yaku,count,probability_pct,ci95_low_pct,ci95_high_pct,"
                     "share_of_wins_pct\n";
        for (int yaku_index = 0; yaku_index < mahjong::Yaku::Length; ++yaku_index) {
            const auto yaku = mahjong::YakuFlags{1} << yaku_index;
            for (std::size_t i = 0; i < scenarios.size(); ++i) {
                const auto count = results[i].yaku_counts[yaku_index];
                const auto interval = wilson_interval(count, trials);
                const double share = results[i].wins == 0
                                         ? 0.0
                                         : 100.0 * static_cast<double>(count) /
                                               results[i].wins;
                std::cout << "role," << scenarios[i].name << ',' << mahjong::Yaku::name(yaku)
                          << ',' << count << ',' << std::fixed << std::setprecision(6)
                          << (100.0 * static_cast<double>(count) / trials) << ','
                          << (100.0 * interval.low) << ',' << (100.0 * interval.high) << ','
                          << share << '\n';
            }
        }
    }
    catch (const std::exception &error) {
        std::cerr << "error: " << error.what() << '\n';
        print_usage();
        return 2;
    }
}
