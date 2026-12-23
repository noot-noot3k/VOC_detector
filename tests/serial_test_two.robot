*** Settings ***
Library    SerialLibrary

*** Test Cases ***
Serial Connection Test
    Connect        /dev/ttyACM0    115200
    Set Timeout    2
    Write          N
    ${data}=       Read
    Should Be Equal    ${data}    N