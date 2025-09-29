@echo off
echo Starting Distributed Monitoring System Demo...

REM Start collector in background
echo Starting Collector...
start "Collector" cmd /k "cd /d %~dp0.. && build\Release\collector.exe"

REM Wait for collector to start
timeout /t 3 /nobreak >nul

REM Start multiple agents
echo Starting Agent 1...
start "Agent 1" cmd /k "cd /d %~dp0.. && build\Release\agent.exe agent-001 \"Production Server 1\" localhost:50051"

timeout /t 2 /nobreak >nul

echo Starting Agent 2...
start "Agent 2" cmd /k "cd /d %~dp0.. && build\Release\agent.exe agent-002 \"Production Server 2\" localhost:50051"

timeout /t 2 /nobreak >nul

echo Starting Agent 3...
start "Agent 3" cmd /k "cd /d %~dp0.. && build\Release\agent.exe agent-003 \"Test Server\" localhost:50051"

echo.
echo Demo started! You should see:
echo - Collector window with gRPC and HTTP servers
echo - 3 Agent windows collecting and sending metrics
echo.
echo HTTP API endpoints:
echo - http://localhost:8080/health
echo - http://localhost:8080/nodes
echo - http://localhost:8080/status
echo.
echo Press any key to stop all processes...
pause >nul

REM Kill all processes
taskkill /f /im collector.exe >nul 2>&1
taskkill /f /im agent.exe >nul 2>&1

echo Demo stopped.

