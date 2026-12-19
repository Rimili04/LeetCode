# Write your MySQL query statement below
WITH RECURSIVE hierarchy AS (
    -- Find the CEO
    SELECT
        employee_id,
        employee_name,
        manager_id,
        salary,
        1 AS level
    FROM Employees
    WHERE manager_id IS NULL

    UNION ALL

    -- Find employees reporting to each employee
    SELECT
        e.employee_id,
        e.employee_name,
        e.manager_id,
        e.salary,
        h.level + 1
    FROM Employees e
    JOIN hierarchy h
        ON e.manager_id = h.employee_id
),

reports AS (
    -- Find direct reports
    SELECT
        m.employee_id AS manager_id,
        e.employee_id AS report_id,
        e.salary
    FROM Employees m
    JOIN Employees e
        ON e.manager_id = m.employee_id

    UNION ALL

    -- Find indirect reports
    SELECT
        r.manager_id,
        e.employee_id,
        e.salary
    FROM reports r
    JOIN Employees e
        ON e.manager_id = r.report_id
),

team_summary AS (
    SELECT
        manager_id,
        COUNT(*) AS team_size,
        SUM(salary) AS team_salary
    FROM reports
    GROUP BY manager_id
)

SELECT
    h.employee_id,
    h.employee_name,
    h.level,
    COALESCE(t.team_size, 0) AS team_size,
    h.salary + COALESCE(t.team_salary, 0) AS budget
FROM hierarchy h
LEFT JOIN team_summary t
    ON h.employee_id = t.manager_id
ORDER BY
    h.level ASC,
    budget DESC,
    h.employee_name ASC;