-- SAFE visual-only effect (no exploits)

local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local player = Players.LocalPlayer
local camera = workspace.CurrentCamera

-- GUI
local gui = Instance.new("ScreenGui")
gui.ResetOnSpawn = false
gui.Parent = player:WaitForChild("PlayerGui")

local frame = Instance.new("Frame", gui)
frame.Size = UDim2.fromScale(0.2, 0.15)
frame.Position = UDim2.fromScale(0.4, 0.4)
frame.BackgroundColor3 = Color3.fromRGB(25,25,25)
frame.Active = true
frame.Draggable = true

local toggle = Instance.new("TextButton", frame)
toggle.Size = UDim2.fromScale(1, 0.6)
toggle.Text = "Fake Desync: OFF"
toggle.BackgroundColor3 = Color3.fromRGB(60,60,60)
toggle.TextColor3 = Color3.new(1,1,1)

local close = Instance.new("TextButton", frame)
close.Size = UDim2.fromScale(1, 0.4)
close.Position = UDim2.fromScale(0, 0.6)
close.Text = "Close"
close.BackgroundColor3 = Color3.fromRGB(120,40,40)
close.TextColor3 = Color3.new(1,1,1)

local enabled = false
local conn

toggle.MouseButton1Click:Connect(function()
	enabled = not enabled
	toggle.Text = enabled and "Fake Desync: ON" or "Fake Desync: OFF"

	if enabled then
		conn = RunService.RenderStepped:Connect(function()
			camera.CFrame = camera.CFrame * CFrame.new(
				math.random(-3,3)/100,
				math.random(-3,3)/100,
				0
			)
		end)
	else
		if conn then conn:Disconnect() end
	end
end)

close.MouseButton1Click:Connect(function()
	if conn then conn:Disconnect() end
	gui:Destroy()
end)
