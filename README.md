# Fluensia Loader

[**Watch the showcase on Streamable**](https://streamable.com/exjkla)

![Fluensia loader with a sign-in panel, game carousel and pixel clouds](docs/preview.jpg)

This Dear ImGui loader pairs a glass sign-in panel with a carousel of game cards. Pixel clouds drift behind both windows. The launch animation leads into a twelve-page interface with four skies, eight accent colors and interactive 3D previews.

| Sign-in | Glass panels | Skin preview | 3D figure |
| --- | --- | --- | --- |
| ![Loader and game cards](docs/launcher.png) | ![Settings in English](docs/menu.png) | ![Weapon and animated hands](docs/skins.png) | ![3D character](docs/agent.png) |

## Try it

1. Enter the sample input `A1B2C3D4E5F6G7H8` and click **Войти** (Sign in). The field checks the length locally. Use sample text only.
2. Browse the cards or press **Ctrl + K** to search. On **Игры** (Games), click **Запустить** (Launch) and wait for the transition.
3. For English, open **Меню** at the bottom of the sidebar and change **Язык** (Language). This setting applies to the second window. The loader uses Russian.
4. Switch between day, sunset, night and monochrome. Adjust the cloud pixel size or toggle the glass effect. On **Skins**, drag the model to rotate it and toggle the hand preview.

Sign-in and launch are simulated locally. The interface uses sample data and runs independently of games and online services.

## Build on Windows

1. Download the entire repository and extract the ZIP, or clone the repository.
2. Open [Fluensia.sln](Fluensia.sln) in Visual Studio 2022 or 2026 with **Desktop development with C++** and a Windows SDK installed.
3. Select **Release | x64** and press **Ctrl+F5**. The build embeds its fonts, shaders and artwork in `bin/Release/Fluensia.exe`.

From PowerShell in the repository root, `.\build.ps1 -Test` builds the solution and runs 6,000 frames of offline input tests. CMake is also supported.

```powershell
cmake -S . -B build/cmake -A x64
cmake --build build/cmake --config Release
```

## Source layout

Open [gui.cpp](framework/gui.cpp) for the menu or [main.cpp](framework/main.cpp) for the Windows host. The [Visual Studio project](framework/Fluensia.vcxproj) groups [headers](framework/headers), [helpers](framework/helpers), [widgets](framework/widgets), [settings](framework/settings), [resources](framework/data) and [input tests](framework/tests). The [property sheet](framework/settings/Project.props) defines the build paths. [Dear ImGui](thirdparty/imgui) is included.

Start with the [loader](framework/helpers/launcher.cpp), [sign-in panel](framework/helpers/signin.cpp) and [games](framework/helpers/games.cpp). The [sky](framework/helpers/sky.cpp), [clouds](framework/helpers/clouds.cpp) and [glass panels](framework/helpers/pane.cpp) draw the background. Edit the [page data](framework/settings/content.cpp) or [English labels](framework/settings/menu_words.cpp) to change the second window.

## Credits

Original interface design by **Rezdesign**. Independent C++20 and DirectX 11 recreation by **[Code Engine](https://discord.gg/f2JN3Uxuhp)**. This project is unaffiliated with Rezdesign or the game publishers. See [third-party licenses](LICENSES.md).
