M = {}

M.step = .1
M.xmin = -6.28
M.xmax = 6.28
M.ymin = -2
M.ymax = 2

function M.f(x)
    return math.sin(x)
end

return M
