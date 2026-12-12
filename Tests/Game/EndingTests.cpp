#include "Cow/Moo.h"
#include "Ending.h"
#include "Props/Barn.h"

#include <NanoTest/NanoTest.h>

#include <cmath>

using namespace nano;
using namespace Cows;

namespace
{
Game foundGame(float sinceFound)
{
    auto game = Game {};
    game.reset(3);
    game.state = Game::State::Found;
    game.sinceFound = sinceFound;
    return game;
}
} // namespace

auto tRiseEnds = test("Ending/titleRiseEnds") = []
{
    check(Ending::titleRise(0.f) == 0.01f);
    check(Ending::titleRise(Ending::titleDelay + Ending::titleRiseTime) == 1.f);
};

auto tRiseMonotonic = test("Ending/titleRiseNeverFalls") = []
{
    auto last = 0.f;

    for (auto seconds = 0.f; seconds < Ending::loopTime; seconds += 0.013f)
    {
        auto rise = Ending::titleRise(seconds);
        check(rise >= last);
        last = rise;
    }
};

auto tPlacementFinite = test("Ending/titlePlacementIsFinite") = []
{
    for (auto seconds: {0.f, 1.f, 3.f, Ending::loopTime})
    {
        auto placement = Ending::titlePlacement(foundGame(seconds));

        for (auto column = 0; column < 4; ++column)
        {
            auto values = placement.column(column);
            check(std::isfinite(values.x) && std::isfinite(values.y)
                  && std::isfinite(values.z) && std::isfinite(values.w));
        }
    }
};

auto tLoops = test("Ending/loopsAfterLoopTime") = []
{
    check(!Ending::hasEndingPlayedOut(foundGame(0.f)));
    check(!Ending::hasEndingPlayedOut(foundGame(Ending::loopTime)));
    check(Ending::hasEndingPlayedOut(foundGame(Ending::loopTime + 0.001f)));

    auto searching = foundGame(Ending::loopTime + 1.f);
    searching.state = Game::State::Searching;
    check(!Ending::hasEndingPlayedOut(searching));
};

auto tFooter = test("Ending/footerText") = []
{
    struct Expected
    {
        Hints hints;
        std::string searching;
        std::string found;
    };

    auto cases = {
        Expected {Hints::Keys,
                  "wasd / hjkl / arrows to walk  -  space to jump  -  m to "
                  "moo  -  drag to look  -  q to quit",
                  "you found her  -  q to quit"},
        Expected {
            Hints::Touch,
            "find her  -  drag to look  -  moo for a hint  -  back for the menu",
            "you found her"},
        Expected {Hints::Xbox,
                  "left stick to walk  -  A to jump  -  X to moo  -  right "
                  "stick to look  -  "
                  "menu to pause",
                  "you found her  -  A for another meadow  -  menu to pause"},
        Expected {Hints::PlayStation,
                  "left stick to walk  -  cross to jump  -  square to moo  -  "
                  "right stick to look  -  "
                  "options to pause",
                  "you found her  -  cross for another meadow  -  options to pause"},
        Expected {Hints::Nintendo,
                  "left stick to walk  -  B to jump  -  Y to moo  -  right "
                  "stick to look  -  "
                  "+ to pause",
                  "you found her  -  B for another meadow  -  + to pause"},
        Expected {Hints::Gamepad,
                  "left stick to walk  -  A to jump  -  X to moo  -  right "
                  "stick to look  -  "
                  "start to pause",
                  "you found her  -  A for another meadow  -  start to pause"},
    };

    for (const auto& expected: cases)
    {
        auto game = Game {};
        game.reset(3);
        game.start();
        check(footerText(game, "hint", expected.hints, true) == expected.searching);

        game.sinceMoo = mooAnswerDelay + 1.f;
        check(game.isPartnersAnswerShowing());
        check(footerText(game, "hint", expected.hints, true) == "hint");

        game.state = Game::State::Found;
        check(!game.isPartnersAnswerShowing());
        check(footerText(game, "hint", expected.hints, true) == expected.found);
    }
};

auto tFooterWithoutQuit = test("Ending/footerNamesNoQuitWhereTheAppCannotQuit") = []
{
    auto game = Game {};
    game.reset(3);
    game.start();
    check(footerText(game, "", Hints::Keys, false)
          == "wasd / hjkl / arrows to walk  -  space to jump  -  m to moo  -  "
             "drag to look");
    check(footerText(game, "", Hints::Touch, false)
          == footerText(game, "", Hints::Touch, true));
    check(footerText(game, "", Hints::Xbox, false)
          == footerText(game, "", Hints::Xbox, true));

    game.state = Game::State::Found;
    check(footerText(game, "", Hints::Keys, false) == "you found her");
};

auto tGamepadHints = test("Ending/isGamepad") = []
{
    check(!isGamepad(Hints::Keys));
    check(!isGamepad(Hints::Touch));
    check(isGamepad(Hints::Xbox) && isGamepad(Hints::PlayStation)
          && isGamepad(Hints::Nintendo) && isGamepad(Hints::Gamepad));
};

auto tFoundStart = test("Ending/foundStartIsFoundAlongTheStagesHeading") = []
{
    constexpr auto intoTheLoft = 2.f;
    constexpr auto frame = 1.f / 60.f;

    for (auto heading: {std::optional<float> {}, std::optional {intoTheLoft}})
    {
        auto game = Game {};
        game.reset(3);
        game.start();
        game.level = Level {};
        game.level.hideoutHeading = heading;
        game.partner = {5.f, 0.f, 7.f};
        game.player = Ending::foundStart(game);
        game.update(frame, 0.f, 0.f, false);

        check(game.state == Game::State::Found);
        check(std::abs(std::remainder(
                  game.stageHeading - heading.value_or(Ending::foundStartHeading),
                  Maths::twoPi))
              < 1e-4f);
    }
};

auto tLoftFromOutside = test("Ending/loftEndingSeesThePairThroughTheHayDoor") = []
{
    auto level = Level {};
    addBarn(level, {}, 0);
    auto loft = barnSpots({}, 0).loft;
    auto staging = Ending::stagingFor(Level::Hiding::Loft);

    auto target = loft.at + Maths::Vec3 {0.f, staging.cameraHeight, 0.f};
    auto out = Maths::Vec3 {std::sin(loft.heading) * std::cos(staging.cameraPitch),
                            std::sin(staging.cameraPitch),
                            std::cos(loft.heading) * std::cos(staging.cameraPitch)};
    auto eye = target + out * staging.cameraDistance;

    check(Maths::length(level.clearReach(target, eye, 0.f) - eye) < 1e-3f);
    check(level.floorAt({eye.x, eye.z}, eye.y) == 0.f);
};
