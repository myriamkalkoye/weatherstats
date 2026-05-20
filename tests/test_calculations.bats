setup() {
    load '../bats/bats-support/load'
    load '../bats/bats-assert/load'
    export WEATHERSTATS="./weatherstats"
}

@test "Calculate mean correctly" {
  run $WEATHERSTATS summary < examples/valid/yul-simple.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"Mean:"*"-16.85°C"* ]]
}

@test "Calculate median correctly (even count)" {
  run $WEATHERSTATS summary < examples/valid/yul-simple.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"Median:"*"-17.30°C"* ]]
}

@test "Calculate std dev correctly" {
  run $WEATHERSTATS summary < examples/valid/yul-simple.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"Std Dev:"*"2.58°C"* ]]
}

@test "Find minimum temperature" {
  run $WEATHERSTATS range < examples/valid/yvr-spring.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"Coldest: 6.2°C at 06:00"* ]]
}

@test "Find maximum temperature" {
  run $WEATHERSTATS range < examples/valid/yvr-spring.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"Warmest: 12.3°C at 12:00"* ]]
}

@test "Calculate daily range" {
  run $WEATHERSTATS range < examples/valid/yvr-spring.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"Daily range: 6.1°C"* ]]
}

@test "Detect WARMING trend" {
  run $WEATHERSTATS report < examples/valid/yyc-cold.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"Trend: WARMING"* ]]
}

@test "Calculate temperature changes correctly" {
  run $WEATHERSTATS report < examples/valid/yyc-cold.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"+0.7"* ]]
  [[ "$output" == *"+1.5"* ]]
}

@test "Assign correct temperature status" {
  run $WEATHERSTATS report < examples/valid/yyc-cold.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"EXTREME COLD"* ]]
  [[ "$output" == *"VERY COLD"* ]]
}

@test "First observation shows --- for change" {
  run $WEATHERSTATS report < examples/valid/yul-simple.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"---"* ]]
}
