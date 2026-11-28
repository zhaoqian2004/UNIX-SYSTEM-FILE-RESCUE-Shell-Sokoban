# UNIX SYSTEM: FILE RESCUE
## UNIX 시스템 복구를 주제로 한 퍼즐 게임

**기말 프로젝트 보고서**

- 프로젝트명: UNIX SYSTEM: FILE RESCUE
- 개발 환경: C++17, Visual Studio 2022, Raylib
- 참고 프로젝트: Load-n-Lock
- GitHub 주소: https://github.com/zhaoqian2004/UNIX-SYSTEM-FILE-RESCUE-Shell-Sokoban.git
- 개발자: 자오 첸[학번:20241125]

---

## 1. 프로젝트 개요

본 프로젝트는 기존 Sokoban 퍼즐 게임인 Load-n-Lock을 참고하여 개발한 UNIX 시스템 복구 게임이다.

기존 게임의 핵심 기능인 플레이어 이동, 상자 이동, 목표 지점 도달 등의 퍼즐 요소를 유지하면서 UNIX 명령어를 활용한 시스템 복구 미션을 추가하였다.

플레이어는 시스템 관리자 역할을 맡아 각 스테이지의 퍼즐을 해결하고, 가상 터미널에서 파일 및 디렉터리 관리 명령어를 실행하여 시스템을 복구해야 한다.

본 프로젝트의 목표는 퍼즐 게임과 UNIX 명령어 학습을 결합하여 사용자가 게임을 진행하면서 UNIX의 기본적인 파일 관리 및 시스템 복구 과정을 경험할 수 있도록 하는 것이다.

## 2. 개발 목적 및 특징

기존 퍼즐 게임은 주로 공간적 사고와 문제 해결 능력을 요구한다. 본 프로젝트에서는 이러한 퍼즐 요소에 UNIX 명령어 학습 기능을 결합하였다.

주요 특징은 다음과 같다.

1. Sokoban 방식의 퍼즐을 이용한 스테이지 진행
2. UNIX 명령어를 직접 입력할 수 있는 가상 터미널
3. 파일 검색, 권한 변경, 디렉터리 생성, 파일 복사 및 이동 등의 미션
4. 퍼즐 해결 여부와 터미널 미션 진행 상태의 연동
5. 스테이지별 미션 완료를 통한 시스템 복구 진행

## 3. 참고 프로젝트

본 프로젝트는 다음 GitHub 프로젝트를 참고하였다.

- 프로젝트명: Load-n-Lock
- GitHub: https://github.com/h8man/Load-n-Lock.git

참고 프로젝트의 Sokoban 퍼즐 구조와 기본적인 게임 진행 방식을 바탕으로 개발하였다.

기존 게임의 퍼즐 진행 방식에 UNIX 명령어를 활용한 가상 파일 시스템과 스테이지별 복구 미션을 추가하여 새로운 게임 경험을 제공하도록 개선하였다.

참고 프로젝트의 원본 코드와 라이선스 조건을 확인하고, 최종 제출 시 참고 프로젝트의 출처를 명시하였다.

## 4. 주요 기능

### 4.1 Sokoban 퍼즐 시스템

플레이어는 키보드 입력을 통해 이동하며, 상자를 목표 지점으로 이동시켜 스테이지를 해결한다.

상자를 이동할 때 벽이나 다른 상자와의 충돌을 검사하여 이동 가능 여부를 판단한다.

### 4.2 UNIX 가상 터미널

게임 내에서 가상 터미널을 실행하여 UNIX 명령어를 입력할 수 있다.

지원하는 주요 명령어는 다음과 같다.

| 명령어 | 기능 |
|---|---|
| pwd | 현재 디렉터리 경로 확인 |
| ls | 디렉터리 내 파일 및 디렉터리 목록 확인 |
| cd | 디렉터리 이동 |
| mkdir | 디렉터리 생성 |
| touch | 파일 생성 |
| cat | 파일 내용 확인 |
| write | 파일에 내용 작성 |
| chmod | 파일 권한 변경 |
| cp | 파일 복사 |
| mv | 파일 이동 또는 이름 변경 |

### 4.3 가상 파일 시스템

게임 내부에 가상 파일 시스템을 구현하여 실제 운영체제의 파일을 변경하지 않고 파일 및 디렉터리 관리 작업을 수행할 수 있도록 하였다.

가상 파일 시스템은 파일 이름, 파일 내용, 디렉터리 구조 및 권한 정보를 관리한다.

### 4.4 스테이지별 UNIX 미션

각 스테이지는 서로 다른 UNIX 명령어 미션을 제공한다.

- 1단계: system.log 파일 검색 및 내용 확인
- 2단계: config.txt 파일 권한 확인 및 644로 변경
- 3단계: backup 디렉터리 및 recovery.txt 파일 생성
- 4단계: data.txt 파일 복사 및 이름 변경
- 5단계: system 디렉터리와 report.txt 파일 생성 후 복구 정보 작성

### 4.5 퍼즐과 터미널의 연동

각 스테이지에서는 지정된 상자를 목표 지점에 배치해야 터미널 복구 미션을 진행할 수 있도록 설계하였다.

퍼즐 해결 시 “DEVICE CONNECTED!” 메시지를 표시하고, 터미널 미션을 모두 완료하면 “SYSTEM REPAIRED!” 메시지를 표시한다.

이를 통해 퍼즐 진행과 시스템 복구가 하나의 게임 흐름으로 연결되도록 하였다.

### 4.6🎮 Controls & Gameplay

| Key | Action |
| :--- | :--- |
| `W A S D` / `Arrow Keys` | Move player & push crates (Sokoban mode) |
| `T` | Open UNIX Terminal (available after connecting all crates) |
| `Enter` / `Backspace` | Execute or edit commands inside Terminal |
| `Esc` | Close Terminal (when open) / Quit game (when closed) |
| `N` / `P` | Next / Previous level |
| `R` | Reset current level |
| `G` | Toggle sprite graphics / fallback vector graphics |

## 5. 기존 프로젝트 대비 개선 사항

본 프로젝트에서는 참고 프로젝트의 기본 퍼즐 게임 구조를 바탕으로 다음과 같은 기능을 추가하였다.

### 5.1 UNIX 명령어 학습 기능 추가

기존 퍼즐 게임에 UNIX 명령어를 직접 입력하고 결과를 확인할 수 있는 가상 터미널을 추가하였다.

이를 통해 사용자는 게임을 진행하면서 파일 관리 및 디렉터리 관리 명령어를 실습할 수 있다.

### 5.2 가상 파일 시스템 구현

파일과 디렉터리의 생성, 이동, 복사, 내용 확인 및 권한 변경을 처리하는 가상 파일 시스템을 구현하였다.

### 5.3 스테이지별 복구 미션 추가

각 스테이지에 서로 다른 UNIX 미션을 배치하여 게임 진행에 따라 학습 내용이 달라지도록 구성하였다.

### 5.4 퍼즐과 터미널 미션의 연동

퍼즐 해결 여부에 따라 터미널 미션의 진행 가능 여부를 제어하도록 개선하였다.

이를 통해 퍼즐을 해결하지 않고 터미널 미션만 수행하는 방식이 아니라, 퍼즐과 UNIX 미션을 순서대로 해결해야 다음 단계로 진행할 수 있도록 구성하였다.

## 6. 개발 환경 및 구현 기술

- 프로그래밍 언어: C++17
- 개발 도구: Visual Studio 2022
- 그래픽 라이브러리: Raylib
- 게임 구조: Sokoban 퍼즐 기반 스테이지 진행
- 파일 관리: 자체 구현한 가상 파일 시스템
- 입력 처리: 키보드 기반 플레이어 조작 및 터미널 명령어 입력

## 7. 실행 결과 및 시연

본 프로젝트는 퍼즐 해결과 UNIX 터미널 미션을 결합한 게임으로, 플레이어가 스테이지별 복구 작업을 수행할 수 있도록 구성하였다.

시연 영상에서는 다음 내용을 확인할 수 있다.

1. 게임 실행 및 시작 화면/Sokoban 퍼즐 플레이
   <img width="679" height="675" alt="image" src="https://github.com/user-attachments/assets/0441375a-cf4a-470a-ae0f-93847d0d1616" />
   
2. 퍼즐 해결 후 터미널 미션 진행
   <img width="943" height="596" alt="image" src="https://github.com/user-attachments/assets/300558f8-a8fd-4760-9276-f0959904c4e1" />

3. UNIX 명령어 실행 및 결과 확인
   <img width="1107" height="867" alt="image" src="https://github.com/user-attachments/assets/db2b4e2a-bef2-4b9e-9e36-c0a897a45c75" />
   
5. 스테이지 완료 및 다음 스테이지 진행

## 8. 결론

본 프로젝트에서는 기존 Sokoban 퍼즐 게임을 바탕으로 UNIX 명령어 학습 기능을 결합한 시스템 복구 게임을 개발하였다.

가상 터미널과 파일 시스템을 구현하고, 스테이지별 복구 미션을 추가하여 퍼즐 게임과 UNIX 명령어 실습을 연결하였다.

이를 통해 게임의 재미와 기본적인 UNIX 명령어 학습을 동시에 제공하고자 하였다.

향후에는 더 다양한 UNIX 명령어와 파일 시스템 기능을 추가하고, 스테이지별 난이도와 미션 구성을 확장하여 학습 효과를 높일 수 있을 것이다.

## 9. 참고 자료

- Load-n-Lock GitHub: https://github.com/h8man/Load-n-Lock.git
- 본 프로젝트 GitHub:https://github.com/zhaoqian2004/UNIX-SYSTEM-FILE-RESCUE-Shell-Sokoban.git
