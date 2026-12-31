<div align="center">

<img src="docs/images/banner.png" width="100%" alt="Electric Mini Excavator">

<h1>Electric Mini Excavator</h1>

<p><b>유압 대신 전기 모터와 리드스크류로 움직이는 3D 프린트 미니 굴착기</b><br>
<sub>A 3D-printed mini excavator that swaps hydraulics for N20 motors and lead screws</sub></p>

<p>
<a href="#구조">구조</a> &nbsp;•&nbsp;
<a href="#출력">출력</a> &nbsp;•&nbsp;
<a href="#전장">전장</a> &nbsp;•&nbsp;
<a href="#펌웨어">펌웨어</a> &nbsp;•&nbsp;
<a href="docs/ASSEMBLY.md">조립 순서</a> &nbsp;•&nbsp;
<a href="docs/DESIGN.md">설계 문서</a>
</p>

<p>
<img src="https://img.shields.io/badge/status-design%20stage%20%C2%B7%20not%20built-e8590c?style=flat-square" alt="status">
<img src="https://img.shields.io/badge/printer-Bambu%20Lab%20P1S-00ae42?style=flat-square" alt="printer">
<img src="https://img.shields.io/badge/MCU-ESP32-1c7ed6?style=flat-square" alt="mcu">
<img src="https://img.shields.io/badge/actuators-8%20%C3%97%20N20-495057?style=flat-square" alt="actuators">
<img src="https://img.shields.io/badge/license-MIT-212529?style=flat-square" alt="license">
</p>

<img src="docs/images/demo.gif" width="720" alt="굴착 동작 한 사이클 (Try it 시뮬레이션 화면)">

<p><sub>굴착 한 사이클. Claude 3D Builds의 Try it 시뮬레이션 화면이고 실물 영상이 아닙니다. 실제 속도는 이보다 훨씬 느립니다.</sub></p>

<table>
<tr>
<td align="center"><b>8</b><br><sub>구동 축</sub></td>
<td align="center"><b>424 mm</b><br><sub>최대 도달</sub></td>
<td align="center"><b>약 1.6 kg</b><br><sub>질량 (모델 값)</sub></td>
<td align="center"><b>100 g</b><br><sub>설계 버킷 하중</sub></td>
<td align="center"><b>6</b><br><sub>출력 플레이트</sub></td>
<td align="center"><b>0</b><br><sub>유압 부품</sub></td>
</tr>
</table>

</div>

> [!WARNING]
> **설계 단계의 자료입니다. 아직 출력하거나 조립해서 검증하지 않았습니다.**
> 아래의 "통과"는 모두 3D 모델과 계산에서 나온 추정값입니다. 만들기 전에 자격 있는 사람이 설계를 검토해야 합니다.

## 개요

실제 미니 굴착기의 관절 구조(선회, 붐 스윙, 붐, 암, 버킷 링크, 블레이드, 좌우 주행)를 그대로 두고, 유압 계통 전체를 전기 구동으로 바꾼 미니어처입니다.

| 실제 굴착기 | 이 설계 |
|---|---|
| 엔진, 펌프, 탱크, 호스 | 2셀 배터리, 모터 드라이버 4개 (외형은 빈 커버) |
| 유압 실린더 5개 | N20 스크류 모터 + M4 너트 직선 액추에이터 5개 |
| 컨트롤 밸브, 조이스틱 | ESP32 + 스마트폰 브라우저 |
| 선회 모터, 링기어 | N20 모터 + 12잇수 피니언 + 96잇수 링기어 |
| 스위블 조인트 | 6선 슬립링 |
| 주행 모터, 감속 허브 | N20 기어드 모터 직결 2개 |

## 사양

| 항목 | 값 |
|---|---|
| 차체 크기 (작업장치 제외) | 266 × 190 × 295 mm |
| 접은 크기 | 490 × 190 × 325 mm |
| 최대 도달 (붐 하단 핀 기준) | 앞 424 mm |
| 질량 (모델 값) | 약 1.6 kg |
| 구동 축 | 8개 (주행 2, 선회, 붐 스윙, 붐, 암, 버킷, 블레이드) |
| 설계 버킷 하중 | 100 g |
| 액추에이터 스트로크 | 붐 40, 암 30, 버킷 30, 붐 스윙 30, 블레이드 20 mm |
| 액추에이터 속도 | 약 1.75 mm/s (무부하, 판매처 자료) |
| 출력 | 6 플레이트, PETG 약 1,151 g + PLA 약 104 g (서포트 제외) |
| 프린터 | Bambu Lab P1S (256 × 256 × 256 mm) |

## 구조

<div align="center">
<img src="docs/images/section.png" width="820" alt="중앙 단면">
<p><sub>중앙 단면. 실린더 모양 하우징 안에 스크류 액추에이터가 들어 있고, 차체 아래에 선회 베어링과 슬립링이 있습니다.</sub></p>
</div>

<table>
<tr>
<td width="50%"><img src="docs/images/inside.png" alt="덮개를 벗긴 내부"></td>
<td width="50%"><img src="docs/images/reach.png" alt="최대로 뻗은 자세"></td>
</tr>
<tr>
<td align="center"><sub>덮개를 벗긴 모습: ESP32, 드라이버 4개, 스윙 액추에이터</sub></td>
<td align="center"><sub>최대로 뻗은 자세</sub></td>
</tr>
<tr>
<td><img src="docs/images/hero.png" alt="전체 모습"></td>
<td><img src="docs/images/views.png" alt="정면, 윗면, 측면, 아랫면"></td>
</tr>
<tr>
<td align="center"><sub>전체 모습</sub></td>
<td align="center"><sub>정면, 윗면, 측면, 아랫면</sub></td>
</tr>
</table>

기능별 7개 모듈로 나누어 설계하고 마지막에 조립했습니다.

| 모듈 | 구성 |
|---|---|
| M1 주행 | 트랙 프레임, 모터 2개, 12각 스프로킷, 아이들러, 롤러, 링크식 트랙(한쪽 40개), 볼트식 장력 조절 |
| M2 블레이드 | 블레이드, 피벗 핀, 액추에이터 |
| M3 선회 | 쇠구슬 56개 베어링, 링기어, 피니언, 모터, 슬립링 |
| M4 상부 차체 | 프레임, 배터리, ESP32, 드라이버 4개, 덮개, 캐노피 |
| M5 붐 스윙 | 포스트, 수직 핀, 액추에이터 |
| M6 작업장치 | 붐, 암(145 mm), 버킷, 링크 판 4장 |
| M7 직선 액추에이터 | 5곳 공용. 닫힘 100 mm, 편 길이 최대 140 mm |

자세한 내용은 [docs/DESIGN.md](docs/DESIGN.md)에 있습니다.

## 저장소 구성

```
cad/          3D Builds(Partdown) 설계 원본: 부품 파일, 조립 파일, 조립 순서
print/        출력 파일: 플레이트 6개, 각각 3MF와 STL
electronics/  KiCad 회로도와 생성 스크립트
firmware/     ESP32 Arduino 스케치
docs/         설계 문서, 조립 순서, 이미지
```

## 출력

`print/` 폴더의 3MF는 P1S 베드에 맞춰 배치되어 있습니다.

| 플레이트 | 재료 | 높이 | 서포트가 켜진 부품 |
|---|---|---|---|
| 1 | PETG | 52 mm | 트랙 롤러, 상부 프레임 |
| 2 | PETG | 51 mm | 트랙 롤러, 시트, 로드, 트랙 프레임 |
| 3 | PETG | 26 mm | 트랙 롤러, 로드, 붐, 암 |
| 4 | PETG | 84 mm | 로드, 트랙 롤러, 아이들러, 우측 덮개, 버킷 |
| 5 | PETG | 208 mm | 좌측 덮개, 아이들러, 로드, 스윙 포스트 |
| 6 | PLA | 21 mm | 상부 링 |

STL은 같은 배치이지만 출력 설정과 서포트 지정이 들어 있지 않습니다.

## 구매 부품

<details>
<summary>부품 목록 펼치기</summary>


| 부품 | 수량 | 용도 |
|---|---|---|
| 스크류 일체형 N20 모터, 6 V 100:1, M4 × 55 | 5 | 직선 액추에이터 |
| M4 황동 너트 | 5 | 직선 액추에이터 |
| N20 기어드 모터 6 V 380:1 | 2 | 주행 |
| N20 기어드 모터 6 V 298:1 | 1 | 선회 |
| 슬립링 6선, 지름 12 mm | 1 | 선회 배선 |
| DRV8833 듀얼 모터 드라이버 보드 | 4 | 모터 구동 |
| ESP32-DevKitC V4 (WROOM 모듈) | 1 | 제어 |
| 2셀 리튬 배터리 7.4 V, 보호 회로 포함 | 1 | 전원 |
| 5 V 강압 모듈 | 1 | ESP32 전원 |
| 4 mm 쇠구슬 | 56 | 선회 베어링 |
| M2, M3 나사와 너트, 쇠핀 Ø3·Ø4·Ø5 | 여러 개 | 결합과 관절 |
| 2핀 커넥터, 전선, 케이블 타이, 수축 튜브 | 여러 개 | 배선 |

배터리 홀더, ESP32, 드라이버, 강압 모듈의 치수는 구매 전에 넣은 가정값입니다. 실제 부품이 다르면 수납 자리를 고쳐야 합니다.

</details>

## 전장

<div align="center"><img src="docs/images/wiring.png" width="820" alt="배선 회로도"></div>

| 모터 | 드라이버 | IN1 | IN2 | 슬립링 |
|---|---|---|---|---|
| 좌측 주행 | U1 A | GPIO32 | GPIO33 | 1, 2 |
| 우측 주행 | U1 B | GPIO25 | GPIO26 | 3, 4 |
| 블레이드 | U2 A | GPIO27 | GPIO14 | 5, 6 |
| 선회 | U2 B | GPIO13 | GPIO4 | |
| 붐 스윙 | U3 A | GPIO16 | GPIO17 | |
| 붐 | U3 B | GPIO18 | GPIO19 | |
| 암 | U4 A | GPIO21 | GPIO22 | |
| 버킷 | U4 B | GPIO23 | GPIO5 | |

- 배터리는 드라이버 4개의 VIN과 강압 모듈로 직접 연결됩니다.
- 모터 정격이 6 V이므로 펌웨어가 출력 비율을 약 71 %(6 V ÷ 8.4 V)로 제한합니다.
- 회로에 전원 스위치와 퓨즈는 아직 없습니다.

## 펌웨어

`firmware/excavator_firmware/excavator_firmware.ino` (Arduino-ESP32 코어 3.x, 추가 라이브러리 없음)

- ESP32가 Wi-Fi를 열고, 스마트폰 브라우저에서 `http://192.168.4.1`로 조종합니다.
- 버튼을 누르고 있는 동안만 움직이고, 명령이 0.4초 동안 없으면 모든 모터를 끕니다.
- 올리기 전에 `AP_PASS`를 8자 이상의 비밀번호로 바꿔야 합니다.

## 검증 상태


| 항목 | 방법 | 결과 |
|---|---|---|
| 부품 간 간섭 | 기본 자세 정밀 검사, 관절 16개 각 13단계 이동 | 추정 통과 |
| 접은 버킷과 하부 | 1,368개 자세 격자 | 겹침 없음 (추정) |
| 전 구간 연속 간섭 검사 | | **실행하지 않음** |
| 붐 추력 (100 g) | 계산 | 필요 29 N, 정격 56 N |
| 전복 (최대로 뻗고 100 g) | 무게중심 계산 | 복원/전복 비 약 1.4 |
| 나사·핀 공구 접근 | 직선 경로 검사 70개 | 69개 추정 통과, 1개 의심 |
| 회로 연결 | 회로도를 다시 읽어 의도와 대조 (92개) | 일치 |
| KiCad ERC | | **실행하지 않음** |
| 펌웨어 논리 | 대역 헤더로 PC에서 시험 | 통과 |
| 펌웨어 ESP32 컴파일, 실제 보드 | | **하지 않음** |
| 강도 (응력 해석) | | **하지 않음** |
| 실물 출력과 조립 | | **하지 않음** |

## 알려진 한계

- 액추에이터에 위치 센서가 없어, 끝 멈춤에 닿아도 모터가 계속 밉니다.
- 액추에이터가 느립니다. 붐을 끝에서 끝까지 움직이는 데 23초 이상 걸립니다.
- 붐을 끝까지 내리면 버킷이 지면 아래로 내려갑니다.
- 선회 베어링의 구슬 틈과 기어 이면 틈이 약 0.1 mm로, FDM 출력 오차와 같은 크기입니다.
- 트랙 핀은 모델에 없습니다. 1.75 mm 필라멘트 조각 80개를 잘라 씁니다.
- 작업장치 전선은 스윙 포스트를 넘어가야 하고, 전선 자체는 모델에 없습니다.

## 안전

- 액추에이터는 정지 시 약 445 N을 낼 수 있습니다. 전원이 들어온 동안 관절, 트랙, 기어에 손을 넣지 마세요.
- 리튬 배터리는 보호 회로가 있는 것을 쓰고, 합선되지 않게 하세요.
- 쇠구슬과 작은 부품은 삼킬 수 있는 크기입니다.
- 최대로 뻗은 상태에서 버킷 하중이 약 160~210 g이면 넘어갑니다(계산값).

## 만든 방법

메커니즘은 Machines Inside 3D의 영상 [How a Mini Excavator Works [3D]](https://youtu.be/miTBoBJVIjs)를 참고했고, 모델링과 검사는 Claude 3D Builds로 진행했습니다. 회로도는 KiCad 형식입니다.

## 라이선스

[MIT](LICENSE)
