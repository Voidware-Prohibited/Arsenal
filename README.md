<h1 align="center">Arsenal</h1>
<p align="center">
	<b>GAS-based Tetris-style Inventory System</b>
</p>

<p align="center">
<img src="Arsenal.png" alt="Arsenal">
</p>

<p align="center">
     <a href="https://github.com/Voidware-Prohibited/Arsenal/commits/master"><img src="https://img.shields.io/github/last-commit/Voidware-Prohibited/Arsenal.svg?logo=forgejo&logoColor=white" alt="Last commit"></a>&nbsp;
     <a href="https://github.com/Voidware-Prohibited/Arsenal/commits/master"><img src="https://img.shields.io/github/check-runs/Voidware-Prohibited/Arsenal/stable?logo=forgejo&logoColor=white&label=CI" alt="CI"></a>&nbsp;
     <a href="https://github.com/Voidware-Prohibited/Arsenal/commits/master"><img src="https://img.shields.io/github/checks-status/Voidware-Prohibited/Arsenal/stable?logo=forgejo&logoColor=white" alt="Checks Status"></a>&nbsp;
     <a href="https://github.com/Voidware-Prohibited/Arsenal/commits/master"><img src="https://img.shields.io/codecov/c/github/Voidware-Prohibited/Arsenal/stable?logo=codecov&logoColor=white" alt="Coverage"></a>&nbsp;
</p>
<p align="center">
     <a href="https://github.com/Voidware-Prohibited/Arsenal/issues"><img src="https://img.shields.io/github/issues-raw/Voidware-Prohibited/Arsenal.svg?logo=forgejo&logoColor=white" alt="Issues"></a>&nbsp;
     <a href="https://github.com/Voidware-Prohibited/Arsenal/pulls"><img src="https://img.shields.io/github/issues-pr-raw/Voidware-Prohibited/Arsenal.svg?logo=forgejo&logoColor=white" alt="Pull requests"></a>&nbsp;
     <a href="https://github.com/Voidware-Prohibited/Arsenal/blob/master/LICENSE"><img src="https://img.shields.io/badge/VOIDWARE%20License-silver?style=flat&logo=unlicense&logoColor=white&label=License&color=white" alt="VOIDWARE License"></a>
</p>
<p align="center">
     <a href="https://github.com/sponsors/colorindarkness"><img src="https://img.shields.io/github/sponsors/colorindarkness.svg?logo=github&logoColor=white" alt="Become a Sponsor"></a>&nbsp;
     <a href="https://www.patreon.com/colorindarkness"><img src="https://img.shields.io/endpoint.svg?url=https%3A%2F%2Fshieldsio-patreon.vercel.app%2Fapi%3Fusername%3Dcolorindarkness%26type%3Dpatrons" alt="Become a Patron"></a>&nbsp;
     <a href="https://ko-fi.com/colorindarkness"><img alt="Support me on Ko-fi" src="https://img.shields.io/badge/support_me_on-Ko--fi-red?link=https%3A%2F%2Fko-fi.com%2Fcolorindarkness"></a>&nbsp;
     <a href="https://liberapay.com/colorindarkness"><img alt="Support me on Liberapay" src="https://img.shields.io/badge/support_me_on-liberapay-yellow?link=https%3A%2F%2Fliberapay.com%2Fcolorindarkness%2F"></a>
</p>

> [!NOTE]
> Following the acquisition of GitHub by Micro$lop, we have taken principled action and have begun primarily hosting code and content on [Codeberg](https://codeberg.org/Voidware-Prohibited/). Mirrors will still be maintained on [GitHub](https://github.com/Voidware-Prohibited/Arsenal/) and [GitLab](https://gitlab.com/Voidware-Prohibited/Arsenal/).

Arsenal is a GAS-based Tetris-style Inventory System. A part of the [Target Vector](https://github.com/Voidware-Prohibited/TargetVector/) framework.

[📚Wiki](../../wiki/) • [📘Documentation](https://arsenal.notion.site/2be59e501e7a4bf583437d1636bc7f2f?v=ac361eb5a6a14081892ff9a68e3e7a44/) • [📑Arsenal Notion](https://arsenal.notion.site/2be59e501e7a4bf583437d1636bc7f2f?v=ac361eb5a6a14081892ff9a68e3e7a44/) • [🐤Twitter](https://x.com/Arsenal/) • [🗨️Discord](discord://colorindarkness/)

# Introduction
- GAS-based Tetris-style Inventory System
- 2D Texture or 3D Mesh Display Modes
- Grant Actors Gameplay Abilities, Gameplay Effects when items are in Inventory or when Consumed
- Arcana/Smart Object Integration

## Implementation Goals
- Empower Individuals and small independent Studios with AAA Feature Parity or better.
- Promote and Advance the Free and Open Source Software Movement.
- Utilize the latest Technologies and Methodologies.
- Maintain a Modular, Configurable and Data-oriented Design.
- Adhere to, promote and facilitate adherance to Coding Standards and Style Guides.
- Encourage and Facilitate the use of Versioning Systems and CI/CD.
- Performance and Optimization by Design.
- Do Cool Procedural Stuff.

# Features

> [!WARNING]
> _Arsenal is under heavy development, including a rewrite to utilze GAS, Modular features and new technologies. Many features may not be finished or production-ready. Use at your own risk._


- Grant Actors Gameplay Abilities, Gameplay Effects when items are in Inventory or when Consumed
- Modular Compartment System
- GAS-based Inventory Item Action system; search Compartments, load bullets into magazines, manage Attachments and more.
- Drag and Drop Support
- 2D Texture or 3D Mesh Display Modes
- Arcana/Smart Object Integration

## Features In Development
- Contextual Animation

## Bonus Features
- Inventory Widgets with Live Actor Render Target
- Advanced Materials
- SDF Icon Fonts

## Planned Features
- Animated Materials

# Requirements
- Unreal Engine 5.7 or later

## Build from Source Requirements
- A working UE5 C++ Integrated Developement Environment(IDE)
     - Tested: Jetbrains Rider, VS Code, Visual Studio (Windows)
     - Untested: XCode (MacOS), Jetbrains Rider, VS Code, Visual Studio (Linux)
- clang -20 13.0.1

## Engine Plugins
The following are built-in Engine plugins that are enabled in the Plugins window. Warning: some plugins may be Experimental or Beta software.
- [Gameplay Abilities](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/GameplayAbilities/)
- GameplayTasks
- SmartObjectsModule
- GameplayBehaviorsModule
- GameplayBehaviorSmartObjectsModule
- CommonUI
- ContextualAnimation

## CI System Requirements
Systems performing Continous Intergration Workflows will have additional requirements depending on the CI solution used.
- Git
- OpenCppCoverage
- Domain Name or ngrok (For Self Hosted CI)
- Workflow Actions services and Runners configured for Forgejo/Codeberg, GitHub or GitLab
- Jenkins and Java 11 (For Jenkins)

# Installation
[Complete Installation Instructions](../..//wiki/Installation/)

**Quick Install**

1. Install and setup (if required) all dependencies
2. Clone/download Arsenal into your projects Plugin folder
3. (Re)Build Project with the `BuildPlugin.bat` Script or your IDE
4. Once compilation is successful you can now begin using Arsenal in your project

## Available Scripts
- `./BuildPlugin.bat` - Build Plugin Batch Script
- `./BuildPlugin.sh` - Build Plugin Shell Script
- `./RunAutomatedTests.bat` - Run Automated Tests Batch Script
- `./RunAutomatedTests.sh` - Run Automated Tests Shell Script

# Getting Started
[Getting Started](../..//wiki/GettingStarted/)
Five(5) C++ Character classes and four(4) example Blueprint classes are provided, each with their respective feature-sets, defined by `ArsenalCharacterSettings`, `GameplaySystemInitalizationDataAsset` and any additional Actor Components Settings.

```
├──Components/				
    ├── ArsenalComponent/   # Inventory Component
├──Interfaces/				  # 
    ├── ArsenalInterface/	  # Interface
```

Create a child C++ class or blueprint of any `ArsenalCharacter` subclass to create your own custom Character, or simply Copy and existing Blueprint class derived from any of these classes.

# Settings
Arsenal is designed to be extremely configurable by with Data Assets. Most [Settings](../..//wiki/Settings/) are centralized in the [ArsenalCharacter Settings](../..//wiki/ArsenalSettings/) Data Asset.

## Gameplay Ability System
Default [Gameplay Abilities](/wiki/Settings/GameplayAbilities/) are defined by [Gameplay System Initialization Data](../..//wiki/Settings/GameplayAbilities/).

# CI
CI workflow YAML files are included for Forgejo/Codeberg, GitHub and GitLab. 

`ue-plugin-ci` Build, Test, Code Coverage, Upload to Codecov, Update Changelog, Update Status. Activated with any push.
`ue-plugin-ci-release` Build, Cook, Package, Test, Code Coverage, Upload to Codecov, Update Changelog, Update Status. Activated the a `v*` tag in the commit.
`changelog` Generates and commits CHANGELOG.md. Activated the a `v*` tag in the commit.


## Automated Testing
The provided tests can be run in an Action Workflow or run manually with RunUAT. Learn more about Unreal Engine Automated Testing in the [Run Automated Tests](https://dev.epicgames.com/documentation/unreal-engine/run-automation-tests-in-unreal-engine?lang=en-US) documentation.

- `ArsenalTest_TBD`

## Code Coverage
OpenCodeCoverage will perform Code Coverage analysis and publish and XML file as a Commit Artifact, and can optionally be uploaded to a configured Codecov account. You will need to first generate an Access Token from your Codecov account and add it your Forgejo/Codeberg, GitHub or GitLab Secrets as `CODECOV_TOKEN`.

# Asset Source Files

- [Arsenal-Assets-Photoshop](https://github.com/Voidware-Prohibited/Arsenal-Assets-Photoshop/): Source Assets Photoshop files
- [Arsenal-Assets-Textures](https://github.com/Voidware-Prohibited/Arsenal-Assets-Textures/): Source Assets Texture files
- [Arsenal-Assets-Audio](https://github.com/Voidware-Prohibited/Arsenal-Assets-Audio/): Source Assets Audio files

# Contributions

Contibutors and PRs are welcome! If you wish to contribute, please read [CONTRIBUTING.md](docs/CONTRIBUTING.md) in its entirety.
Please also read [CODE_OF_CONDUCT.md](docs/CODE_OF_CONDUCT.md) and [GOVERNANCE.md](docs/GOVERNANCE.md).

# License

This project is under the VOIDWARE license:

- **MIT License**: Available for absoultely free under the [MIT License](LICENSE.md) for most Individuals and Organizations
- **Commercial License**: For Individuals, Organization, Industries or Applications is listed in the [Commercial License](LICENSE-Commercial.md)
- **Marketplace License(s)**: Versions licensed for listing in online marketplaces like Fab or Unity Asset Store

If you, your Organization, Industry or Application is listed in the [Commercial License](LICENSE-Commercial.md), please [Contact Us](https://voidwarex.com/contact/) to purchase one.

Any git submodules are covered by their respective licenses. Content listed in the Attributions are covered by their respective licenses.

# Attributions
[ATTRIBUTIONS](ATTRIBUTIONS.md)

# Special Thanks

- 