# SKSE 플러그인 (C++)

가장 무거운 방법입니다. `00-도구-고르기.md`에서 INI, ESP 패치, Papyrus로 안 된다는 것을 확인한 뒤에 씁니다.

## 이럴 때

- 엔진 동작 자체를 바꿔야 할 때(게임 함수 후킹, 성능 개선)
- Papyrus로는 너무 느리거나 접근할 수 없는 정보가 필요할 때
- 스크립트로 만들 수 없는 새 시스템

SKSE는 Steam판과 GOG판용이 따로 있습니다. 지원하는 판은 [SKSE 공식 사이트](https://skse.silverlock.org/)에서 확인하세요. Microsoft Store·Game Pass판은 SKSE를 쓸 수 없습니다.

이 템플릿은 **1.5.97, 1.6.x, 1.7.x**를 대상으로 합니다. SKSE는 게임 버전에 맞는 최신판을 씁니다. 게임에서는 1.6.1170과 1.7.104(Steam판)에서만 확인했습니다. VR은 대상에서 제외합니다. 게임 버전은 MO2가 실행하는 게임 폴더(`Stock Game` 등)에 있는 `SkyrimSE.exe`의 속성 → 자세히에서 확인합니다. Steam 폴더의 exe와 버전이 다를 수 있습니다.

## 1. 준비물 설치 (처음 한 번)

1. **Visual Studio 2022** (Community 무료판 또는 Build Tools)
   - 설치 프로그램에서 **"C++를 사용한 데스크톱 개발"** 워크로드를 고릅니다. 이 워크로드에 들어 있는 "Windows용 C++ CMake 도구"(CMake와 Ninja)를 빼지 마세요.
   - 템플릿은 CMake 3.28 이상이 필요합니다. 오래된 VS 2022라면 Visual Studio Installer에서 최신으로 업데이트합니다.
   - 템플릿은 VS 2022의 v143 도구(MSVC 14.44)로 시험했습니다. 2022가 없으면 `build.cmd`가 더 새 버전을 쓰지만, 그 조합은 시험하지 않았습니다.
2. **Git for Windows**: [git-scm.com](https://git-scm.com/download/win)
3. **vcpkg**: C++ 라이브러리 관리 도구입니다. PowerShell에서 아래 두 줄을 실행합니다.
   ```powershell
   git clone https://github.com/microsoft/vcpkg C:\vcpkg
   ```
   ```powershell
   C:\vcpkg\bootstrap-vcpkg.bat
   ```
   - `C:\vcpkg`에 두면 `build.cmd`가 알아서 찾습니다. 다른 곳에 뒀다면 환경 변수 `VCPKG_ROOT`에 그 경로를 넣습니다. **경로에 공백이 없어야 합니다**(`build.cmd`가 확인합니다).
   - 템플릿의 `vcpkg-configuration.json`과 `cmake/ports/`에서 라이브러리 버전을 고정합니다.

## 2. 새 플러그인 만들기

1. 키트의 `skse-template` 폴더를 작업할 곳에 복사합니다. 예: `C:\skse\MyCoolPlugin`
   - **폴더 이름이 빌드 폴더 이름이 됩니다**(`C:\skse-build\<폴더 이름>`). 플러그인마다 다른 폴더 이름을 쓰세요. 같은 이름의 폴더 두 개를 빌드하면 빌드 파일이 섞입니다.
   - 한글과 공백이 든 폴더 이름도 쓸 수 있습니다. 다른 개발 도구와 함께 쓸 때는 영문·숫자로 된 짧은 경로를 권합니다.
   - 템플릿 폴더에는 `LICENSE`(MIT)가 함께 들어 있습니다. 이 안내 문서는 키트에 있으니, 키트 폴더도 지우지 말고 두세요.
2. `skse-template/README.md`의 "이름 바꾸기"대로 이름과 버전을 바꿉니다.
   - 이름을 바꾸기 전에 한 번 빌드했다면 `C:\skse-build\<폴더 이름>\package`에 옛 이름의 DLL이 남습니다. 그 폴더를 지우고 다시 빌드하세요.
3. 복사한 폴더의 `build.cmd`를 실행합니다. 처음에는 CommonLibSSE-NG를 받아서 빌드하느라 몇 분 걸립니다(시험한 PC에서 약 4분, PC와 인터넷 속도에 따라 더 걸릴 수 있음). 다음 빌드부터는 버전과 빌드 설정이 같으면 vcpkg가 만들어 둔 라이브러리를 다시 씁니다.
4. `BUILD OK`가 나오면 DLL은 `C:\skse-build\<폴더 이름>\package\SKSE\Plugins`에 있습니다. (`C:`는 시스템 드라이브입니다. `SKSE_BUILD_ROOT`로 바꿀 수 있습니다.)

**빌드는 항상 `build.cmd`로 합니다.** Visual Studio의 "폴더 열기"나 VS Code가 CMake 구성을 자동으로 시작하면 `... is not set` 오류로 멈춥니다. 이때 드라이브 맨 위에 `<폴더 이름>\build` 같은 빈 빌드 폴더가 생길 수 있으니 지워도 됩니다. 편집은 편집기로 하고 빌드는 `build.cmd`로 하세요.

### 빌드하자마자 MO2에 넣기

MO2에 빈 모드 폴더(예: `mods\MyCoolPlugin`)를 만들고, 같은 창에서 경로를 지정한 뒤 빌드합니다.

```powershell
$env:DEPLOY_DIR = "G:\MO2\mods\MyCoolPlugin"; .\build.cmd
```

- 빌드할 때마다 DLL이 그 모드 폴더의 `SKSE\Plugins`로 복사됩니다(같은 이름의 DLL은 덮어씀). MO2에서 그 모드를 켜 두면 바로 게임에서 시험할 수 있습니다.
- `build.cmd`는 드라이브 맨 위, `Data` 폴더, `Stock Game`·`steamapps\common` 아래로의 복사를 거부합니다. `mods` 바로 아래가 아닌 폴더면 경고를 냅니다.
- 이 설정은 그 PowerShell 창을 닫을 때까지 남습니다. 다른 플러그인을 빌드하기 전에 `$env:DEPLOY_DIR = $null`로 지우세요. 안 그러면 다른 플러그인 DLL도 그 폴더로 복사됩니다.

### 배포용 zip

```powershell
.\build.cmd zip
```

`C:\skse-build\<폴더 이름>\<플러그인 이름>-<버전>.zip`이 생깁니다. 안에는 `SKSE\Plugins\<이름>.dll`과, DLL에 함께 들어간 라이브러리의 라이선스 고지(`<이름>-licenses\`)가 들어 있습니다.

템플릿 소스는 MIT이고, DLL에 포함되는 CommonLibSSE-NG는 GPL-3.0-or-later입니다. 혼자 쓰면 따로 할 일은 없습니다. DLL을 넥서스 등에 올릴 때는 플러그인 폴더 전체(소스, `build.cmd`, `cmake` 폴더 포함)를 GPL 호환 라이선스로 공개 저장소에 올리고, 배포 페이지에 그 주소를 적으세요. 라이브러리 소스는 `cmake/ports`에 적힌 주소와 버전으로 받을 수 있습니다. [CommonLibSSE-NG 라이선스와 예외 조항](https://github.com/alandtse/CommonLibSSE-NG/tree/v12.1.0#license)

## 3. 게임에서 확인하기

1. `package` 폴더 안의 내용을 새 MO2 모드 폴더에 넣습니다(`DEPLOY_DIR`로 빌드했다면 이미 들어 있습니다). MO2에서 시험용 프로필을 고르고, 그 모드와 **Address Library for SKSE Plugins**를 켭니다(왼쪽 목록). 게임 버전에 맞는 Address Library가 없으면 SKSE가 안내 창을 띄우고 플러그인을 불러오지 않습니다(1.5.97에서는 오류 창이 뜬 뒤 게임이 꺼질 수 있습니다). DLL만 든 모드는 오른쪽 플러그인 목록에 나오지 않습니다.
2. MO2의 실행 목록에서 **SKSE(`skse64_loader.exe`)** 를 골라 실행합니다. 게임을 그냥 실행하면 SKSE 플러그인이 로드되지 않습니다.
3. 새 게임을 시작하거나 세이브를 불러옵니다.

시험용 프로그램에서는 1.5.97, 1.6.1170, 1.7.104에서 DLL을 불러와 SKSE 메시지를 받도록 등록하는 데까지 확인했습니다. 실제 게임에서는 1.6.1170과 1.7.104(Steam판)에서 새 게임 시작과 세이브 불러오기를 시험해 아래 동작을 확인했습니다. 다만 1.7.104의 새 게임에서는 로그만 남고 알림은 보이지 않았습니다(아래 3번). 1.5.97 게임에서는 미확인입니다. 다음을 차례로 확인하세요.

1. `문서\My Games\Skyrim Special Edition\SKSE\skse64.log`에 `plugin MyPlugin.dll (...) loaded correctly`가 있습니다. SKSE가 플러그인을 불러왔다는 뜻입니다.
2. `MyPlugin.log`에 `starting`, `Game data loaded`, `Game loaded ...`(새 게임이면 `New game ...`), `Notification requested` 줄이 있습니다.
   - 이 로그는 `skse64.log`와 같은 폴더에 생깁니다. GOG판은 폴더 이름이 `Skyrim Special Edition GOG`입니다(GOG판 게임에서는 미확인).
   - `cmake/ports` 폴더가 없는 예전 템플릿으로 만든 플러그인은 게임 1.7.x에서 동작하지 않거나 게임을 끌 수 있고, 1.6.1130 이상에서는 로그가 `문서\My Games\Skyrim.INI\SKSE`에 생길 수 있습니다. 새 템플릿으로 옮겨 다시 빌드하세요.
   - `Game version ... is not supported` 줄이 있으면 지원 범위 밖의 게임 버전이라서 플러그인 초기화를 건너뛴 것입니다.
   - 못 찾으면 `문서\My Games` 아래에서 `MyPlugin.log`를 검색하세요. 예전 로그가 나올 수 있으니 수정 시간이 방금 게임을 켠 때인지 확인합니다. 그래도 없으면 로그 파일을 만들지 못한 것입니다(플러그인은 로그 없이 계속 동작합니다). 1번으로 로드 여부를 확인하세요.
   - 로그는 게임을 켤 때마다 새로 씁니다. 이전 실행의 로그가 필요하면 게임을 다시 켜기 전에 복사해 두세요.
3. 로딩 화면이 닫힌 뒤 왼쪽 위에 `MyPlugin 1.0.0.0 loaded` 알림이 뜹니다. 2번 로그의 `Notification requested`는 알림을 **요청**한 시점입니다. 화면에 실제로 보였는지는 직접 확인해야 합니다.
   - 로딩 화면이 떠 있는 동안 띄운 알림은 보이기 전에 사라집니다. 그래서 템플릿은 로딩 화면이 닫힐 때까지 기다렸다가 알림을 띄웁니다. 직접 알림을 넣을 때도 같은 방식을 쓰세요.
   - 기본 게임의 마차 오프닝으로 새 게임을 시작하면 알림이 안 보일 수 있습니다. 오프닝의 검은 화면에 가려지는 것으로 보입니다. 이때는 세이브를 불러와 확인하세요.
   - 세이브가 없으면 메인 메뉴에서 콘솔(`~` 키)을 열어 `coc Riverwood`를 입력하고, 마을에 들어간 뒤 F5로 저장하고 F9로 불러옵니다. 마차 오프닝 중에는 저장할 수 없습니다. 이렇게 만든 세이브는 시험에만 쓰세요.
4. `skse64.log`에 플러그인이 없거나 오류가 있으면, 그 줄을 AI에게 보여 주세요.

## AI가 지킬 것

- CommonLibSSE-NG의 클래스·함수 이름은 **빌드에 쓰는 설치된 헤더**(`C:\skse-build\<폴더 이름>\vcpkg_installed\...\include`)로 확인한 뒤 씁니다. 없는 API를 지어내지 않습니다.
  - 이 템플릿은 alandtse/CommonLibSSE-NG v12.1.0을 씁니다. houseCARL `skse-plugin-authoring` 스킬의 예시와 설치된 헤더가 다르면 헤더를 따릅니다.
- 빌드가 성공했다는 것과 게임에서 동작한다는 것은 다릅니다. 빌드 결과와 "게임에서 확인할 것"을 나눠 보고합니다.
- 게임 함수 주소는 게임 버전마다 다릅니다. 주소를 직접 쓰지 말고 Address Library ID(`REL::RelocationID`)를 씁니다. 어떤 버전에서 확인했는지 적습니다.
- 템플릿 DLL은 게임 함수의 주소를 버전별로 찾는 Address Library를 쓰며, 1.7.x의 형식 5(V5)도 지원한다고 SKSE에 알립니다. 게임 버전은 `SKSE::Init`과 주소 조회보다 먼저 확인합니다. 전역 변수나 정적 초기화에서 주소를 조회하면 지원 범위 밖의 버전에서 로그를 남기기도 전에 게임이 꺼질 수 있습니다. `REL::Relocation`은 버전 확인이 끝난 뒤 호출되는 함수 안에서 씁니다. 특정 버전의 구조에 기대는 코드를 넣었다면 시험한 버전을 배포 설명에 적습니다.
- 게임 함수를 후킹하는 코드는 크래시 위험이 큽니다. 무엇을 왜 후킹하는지, 원래 동작을 어떻게 보존하는지를 사용자에게 설명합니다.
- `kNewGame` 메시지는 새 게임이 **로드되기 전**에 옵니다. 그 시점에는 플레이어나 월드를 건드리지 않습니다.

## 배포할 때

- 사용자는 **SKSE**, **Address Library for SKSE Plugins**, **Microsoft Visual C++ 재배포 가능 패키지(x64)** 가 필요합니다. 설명 페이지에 적습니다.
- 지원 대상(1.5.97, 1.6.x, 1.7.x) 중 실제 게임에서 시험한 버전을 적고, 나머지는 "미확인"으로 표시합니다. VR은 지원 대상에서 제외합니다.
- `서식/배포-점검표.md`를 확인합니다.
