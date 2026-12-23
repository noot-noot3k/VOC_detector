*** Settings ***
Library    SerialLibrary

*** Test Cases ***
Example Test
    Connect        /dev/ttyACM0    115200
    Set Timeout    2
    Write          pipi
    ${data}=       Read
    Should Be Equal    ${data}    pipi