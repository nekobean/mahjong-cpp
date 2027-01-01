#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>

#include <algorithm>
#include <numeric>

#include "mahjong/mahjong.hpp"

TEST_CASE("Expected score README sample remains reproducible")
{
    using namespace mahjong;

    TableConfig table_config;
    table_config.rule_flags = RuleFlag::Default;
    table_config.game_mode = GameMode::Yonma;

    RoundState round;
    round.round_wind = Tile::East;
    round.round_number = 1;
    round.honba = 0;

    TableState table;
    table.kyotaku = 0;
    table.dora_indicators = {Tile::East};
    table.uradora_indicators = {};

    PlayerState player;
    player.hand = from_mpsz("026m1358p1345579s");
    player.seat_wind = Tile::East;

    ExpectedScoreCalculator::Config config;
    const MergedCount wall = create_wall(table_config, table, player, config.enable_reddora);
    config.sum = std::accumulate(wall.begin(), wall.begin() + 34, 0);

    const auto [stats, searched] =
        ExpectedScoreCalculator::calc(config, table_config, round, table, player, wall);
    REQUIRE(searched > 0);
    REQUIRE(stats.size() == 13);

    const auto &manzu2 = stats.at(0);
    REQUIRE(manzu2.tile == Tile::Manzu2);
    CHECK(manzu2.tenpai_prob.at(1) == Approx(0.8166).margin(0.00005));
    CHECK(manzu2.win_prob.at(1) == Approx(0.2489).margin(0.00005));
    CHECK(manzu2.exp_score.at(1) == Approx(2717.70).margin(0.005));

    const auto souzu3 = std::find_if(stats.begin(), stats.end(), [](const auto &stat) {
        return stat.tile == Tile::Souzu3;
    });
    REQUIRE(souzu3 != stats.end());
    CHECK(souzu3->tenpai_prob.at(1) == Approx(0.6323).margin(0.00005));
    CHECK(souzu3->win_prob.at(1) == Approx(0.1495).margin(0.00005));
    CHECK(souzu3->exp_score.at(1) == Approx(1525.66).margin(0.005));
}
