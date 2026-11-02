"""Patch a CubeMX-generated Core/Src/main.c using only USER CODE blocks.
Usage: python scripts/integrate_cubemx_main.py
Run this from the CubeMX-generated project ROOT, after copying starter files.
Creates main.c.before_co3009.bak once. Refuses to overwrite non-empty USER blocks.
"""
from pathlib import Path
import sys
p=Path('Core/Src/main.c')
if not p.is_file(): sys.exit('Cannot find Core/Src/main.c; run at CubeMX project root.')
s=p.read_text(encoding='utf-8')
if 'App_Init()' in s: sys.exit('Already integrated: App_Init() found. No changes.')
blocks = {
  'Includes': '#include "app.h"\n#include "scheduler.h"',
  '2': 'if (App_Init() == 0U) Error_Handler();\nif (HAL_TIM_Base_Start_IT(&htim2) != HAL_OK) Error_Handler();',
  '4': 'void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)\n{\n    if (htim->Instance == TIM2) SCH_Update();\n}',
}
for tag,code in blocks.items():
  start=f'/* USER CODE BEGIN {tag} */'
  stop=f'/* USER CODE END {tag} */'
  if s.count(start)!=1 or s.count(stop)!=1:
    sys.exit(f'Missing or duplicated USER CODE {tag}; perhaps CubeMX layout differs. Edit manually (see docs/CUBEMX_STEPS.md).')
  a=s.index(start)+len(start)
  b=s.index(stop,a)
  if s[a:b].strip():
    sys.exit(f'USER CODE {tag} is not empty. Merge manually instead of overwriting existing code.')
# Validate required TIM2 initialization before writing.
if 'MX_TIM2_Init();' not in s: sys.exit('TIM2 not generated in main.c. Configure TIM2 first.')
if 'MX_I2C1_Init();' not in s: sys.exit('I2C1 not generated in main.c. Configure I2C1 first.')
backup=p.with_name('main.c.before_co3009.bak')
if not backup.exists(): backup.write_text(s,encoding='utf-8')
for tag,code in blocks.items():
  start=f'/* USER CODE BEGIN {tag} */'
  s=s.replace(start,start+'\n'+code+'\n',1)
p.write_text(s,encoding='utf-8')
print('Integrated successfully. Edit USER CODE BEGIN 3 while(1) to add SCH_Dispatch_Tasks();')
print('See docs/CUBEMX_STEPS.md for detailed instructions.')
