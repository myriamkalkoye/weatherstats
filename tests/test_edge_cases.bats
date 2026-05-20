#!/usr/bin/env bats

setup() {
    load '../bats/bats-support/load'
    load '../bats/bats-assert/load'
    export WEATHERSTATS="./weatherstats"
}

# ANNÉES BISSEXTILES
@test "Accept Feb 29 on leap year 2024" {
    run bash -c "printf 'YUL\n2024-02-29\n12 -5.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
}

@test "Reject Feb 29 on non-leap year 2026" {
    run bash -c "printf 'YUL\n2026-02-29\n12 -5.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 2 ]
    [[ "$output" == *"ERROR:"* ]]
}

@test "Accept Feb 29 on leap year 2000" {
    run bash -c "printf 'YUL\n2000-02-29\n12 -2.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
}

@test "Reject Feb 29 on non-leap year 1900" {
    run bash -c "printf 'YUL\n1900-02-29\n12 -2.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 2 ]
    [[ "$output" == *"ERROR:"* ]]
}

@test "Accept Feb 28 on non-leap year 2026" {
    run bash -c "printf 'YUL\n2026-02-28\n12 -3.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
}

# FRONTIÈRES DE TEMPÉRATURE
@test "Accept temperature exactly at -60.0" {
    run bash -c "printf 'YUL\n2026-01-15\n12 -60.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
}

@test "Accept temperature exactly at +50.0" {
    run bash -c "printf 'YVR\n2026-07-01\n12 50.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
}

@test "Reject temperature at -60.1" {
    run bash -c "printf 'YUL\n2026-01-15\n12 -60.1\n' | $WEATHERSTATS summary"
    [ "$status" -eq 2 ]
    [[ "$output" == *"out of range"* ]]
}

@test "Reject temperature at +50.1" {
    run bash -c "printf 'YVR\n2026-07-01\n12 50.1\n' | $WEATHERSTATS summary"
    [ "$status" -eq 2 ]
    [[ "$output" == *"out of range"* ]]
}

@test "Accept temperature at 0.0" {
    run bash -c "printf 'YUL\n2026-03-15\n12 0.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
}

# TENDANCES
@test "Detect COOLING trend" {
    run bash -c "printf 'YUL\n2026-01-15\n06 5.0\n12 4.0\n18 3.0\n' | $WEATHERSTATS report"
    [ "$status" -eq 0 ]
    [[ "$output" == *"COOLING"* ]]
}

@test "Detect STABLE trend" {
    run bash -c "printf 'YUL\n2026-01-15\n06 5.0\n12 5.2\n18 5.1\n' | $WEATHERSTATS report"
    [ "$status" -eq 0 ]
    [[ "$output" == *"STABLE"* ]]
}

# STATUTS TEMPÉRATURE (seuils réels)
@test "Temperature status EXTREME COLD below -25.0" {
    run bash -c "printf 'YUL\n2026-01-15\n12 -26.0\n' | $WEATHERSTATS report"
    [ "$status" -eq 0 ]
    [[ "$output" == *"EXTREME COLD"* ]]
}

@test "Temperature status VERY COLD between -25 and -15" {
    run bash -c "printf 'YUL\n2026-01-15\n12 -20.0\n' | $WEATHERSTATS report"
    [ "$status" -eq 0 ]
    [[ "$output" == *"VERY COLD"* ]]
}

@test "Temperature status COLD between -15 and -5" {
    run bash -c "printf 'YUL\n2026-01-15\n12 -10.0\n' | $WEATHERSTATS report"
    [ "$status" -eq 0 ]
    [[ "$output" == *"COLD"* ]]
}

@test "Temperature status MILD between -5 and 5" {
    run bash -c "printf 'YUL\n2026-03-15\n12 0.0\n' | $WEATHERSTATS report"
    [ "$status" -eq 0 ]
    [[ "$output" == *"MILD"* ]]
}

@test "Temperature status WARM between 5 and 15" {
    run bash -c "printf 'YVR\n2026-04-01\n12 10.0\n' | $WEATHERSTATS report"
    [ "$status" -eq 0 ]
    [[ "$output" == *"WARM"* ]]
}

@test "Temperature status HOT between 15 and 25" {
    run bash -c "printf 'YVR\n2026-07-01\n12 20.0\n' | $WEATHERSTATS report"
    [ "$status" -eq 0 ]
    [[ "$output" == *"HOT"* ]]
}

@test "Temperature status VERY HOT above 25" {
    run bash -c "printf 'YVR\n2026-07-01\n12 30.0\n' | $WEATHERSTATS report"
    [ "$status" -eq 0 ]
    [[ "$output" == *"VERY HOT"* ]]
}

# HEURES LIMITES
@test "Accept hour 00 minimum" {
    run bash -c "printf 'YUL\n2026-01-15\n00 -10.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
    [[ "$output" == *"00:00"* ]]
}

@test "Accept hour 23 maximum" {
    run bash -c "printf 'YUL\n2026-01-15\n23 -10.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
    [[ "$output" == *"23:00"* ]]
}

@test "Reject hour 24" {
    run bash -c "printf 'YUL\n2026-01-15\n24 -10.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 2 ]
    [[ "$output" == *"ERROR:"* ]]
}

# OBSERVATION UNIQUE
@test "Summary works with single observation" {
    run bash -c "printf 'YUL\n2026-01-15\n12 -10.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
    [[ "$output" == *"Observations: 1"* ]]
}

@test "Range works with single observation zero range" {
    run bash -c "printf 'YUL\n2026-01-15\n12 -10.0\n' | $WEATHERSTATS range"
    [ "$status" -eq 0 ]
    [[ "$output" == *"Daily range: 0.0"* ]]
}

# JOURS DE LA SEMAINE
@test "Correct day Thursday for 2026-01-15" {
    run bash -c "printf 'YUL\n2026-01-15\n12 -10.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
    [[ "$output" == *"Thursday"* ]]
}

@test "Correct day Tuesday for 2026-01-20" {
    run bash -c "printf 'YUL\n2026-01-20\n12 -10.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
    [[ "$output" == *"Tuesday"* ]]
}

# CODES ICAO
@test "Accept ICAO code CYUL" {
    run bash -c "printf 'CYUL\n2026-01-15\n12 -10.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
    [[ "$output" == *"CYUL"* ]]
}

@test "Accept ICAO code CYVR" {
    run bash -c "printf 'CYVR\n2026-03-15\n12 8.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
    [[ "$output" == *"CYVR"* ]]
}

# DATES LIMITES
@test "Accept January 31" {
    run bash -c "printf 'YUL\n2026-01-31\n12 -10.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
}

@test "Reject January 32" {
    run bash -c "printf 'YUL\n2026-01-32\n12 -10.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 2 ]
    [[ "$output" == *"ERROR:"* ]]
}

@test "Accept April 30" {
    run bash -c "printf 'YUL\n2026-04-30\n12 10.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 0 ]
}

@test "Reject April 31" {
    run bash -c "printf 'YUL\n2026-04-31\n12 10.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 2 ]
    [[ "$output" == *"ERROR:"* ]]
}

@test "Reject month 13" {
    run bash -c "printf 'YUL\n2026-13-01\n12 -5.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 2 ]
    [[ "$output" == *"ERROR:"* ]]
}

@test "Reject day 00" {
    run bash -c "printf 'YUL\n2026-01-00\n12 -5.0\n' | $WEATHERSTATS summary"
    [ "$status" -eq 2 ]
    [[ "$output" == *"ERROR:"* ]]
}

# COUVERTURE
@test "Info shows COMPLETE coverage with 24 observations" {
    run $WEATHERSTATS info < examples/valid/yqb-complete.txt
    [ "$status" -eq 0 ]
    [[ "$output" == *"COMPLETE"* ]]
}

@test "Info shows PARTIAL coverage with 12 or more observations" {
    run bash -c "printf 'YUL\n2026-01-15\n00 -18.0\n01 -18.5\n02 -19.0\n03 -19.5\n04 -20.0\n05 -20.5\n06 -19.0\n07 -18.0\n08 -17.0\n09 -16.0\n10 -15.0\n11 -14.0\n' | $WEATHERSTATS info"
    [ "$status" -eq 0 ]
    [[ "$output" == *"PARTIAL"* ]]
}

@test "Info shows SPARSE coverage with fewer than 12 observations" {
    run bash -c "printf 'YUL\n2026-01-15\n00 -18.0\n06 -19.0\n12 -15.0\n18 -17.0\n' | $WEATHERSTATS info"
    [ "$status" -eq 0 ]
    [[ "$output" == *"SPARSE"* ]]
}
