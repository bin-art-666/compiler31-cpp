R"DFA(<svg xmlns='http://www.w3.org/2000/svg' width='900' height='1090' viewBox='0 0 900 1090' role='img' aria-labelledby='title'>
<title id='title'>文法 3-1 词法分析最小 DFA</title>
<defs><marker id='arrow' viewBox='0 0 10 10' refX='9' refY='5' markerWidth='7' markerHeight='7' orient='auto'><path d='M0 0 L10 5 L0 10 Z' fill='#243b53'/></marker></defs>
<rect width='900' height='1090' fill='white'/>
<g font-family='Microsoft YaHei, Noto Sans CJK SC, sans-serif' fill='#183046' font-size='16'>
<text x='38' y='43' font-size='27' font-weight='bold'>文法 3-1 词法分析最小 DFA</text>
<text x='38' y='76' >双框为接受状态。空白跳过，标识符完整匹配后查关键字表。</text>
<rect x='44' y='470' width='96' height='34' rx='8' fill='#f3f6f9' stroke='#243b53' stroke-width='1.6'/>
<text x='92' y='492' text-anchor='middle'>q0</text>
<path d='M 15 487 H 44' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<path d='M 140 487 H 187 M 187 123 V 903' fill='none' stroke='#243b53' stroke-width='1.5'/>
<path d='M 187 123 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='116' >字母</text>
<rect x='321' y='106' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='110' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='128' text-anchor='middle'>q1　id</text>
<path d='M 187 175 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='168' >数字</text>
<rect x='321' y='158' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='162' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='180' text-anchor='middle'>q2　num</text>
<path d='M 187 227 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='220' >空白</text>
<rect x='321' y='210' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='214' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='232' text-anchor='middle'>q3　空白</text>
<path d='M 187 279 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='272' >+</text>
<rect x='321' y='262' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='266' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='284' text-anchor='middle'>q4　+</text>
<path d='M 187 331 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='324' >-</text>
<rect x='321' y='314' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='318' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='336' text-anchor='middle'>q5　-</text>
<path d='M 187 383 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='376' >*</text>
<rect x='321' y='366' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='370' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='388' text-anchor='middle'>q6　*</text>
<path d='M 187 435 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='428' >/</text>
<rect x='321' y='418' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='422' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='440' text-anchor='middle'>q7　/</text>
<path d='M 187 487 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='480' >(</text>
<rect x='321' y='470' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='474' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='492' text-anchor='middle'>q8　(</text>
<path d='M 187 539 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='532' >)</text>
<rect x='321' y='522' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='526' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='544' text-anchor='middle'>q9　)</text>
<path d='M 187 591 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='584' >∨</text>
<rect x='321' y='574' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='578' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='596' text-anchor='middle'>q10　∨</text>
<path d='M 187 643 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='636' >∧</text>
<rect x='321' y='626' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='630' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='648' text-anchor='middle'>q11　∧</text>
<path d='M 187 695 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='688' >¬</text>
<rect x='321' y='678' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='682' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='700' text-anchor='middle'>q12　¬</text>
<path d='M 187 747 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='740' >;</text>
<rect x='321' y='730' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='734' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='752' text-anchor='middle'>q13　;</text>
<path d='M 187 799 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='792' >&lt;或&gt;</text>
<rect x='321' y='782' width='154' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='325' y='786' width='146' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='398' y='804' text-anchor='middle'>q14　rop</text>
<path d='M 187 851 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='844' >=或!</text>
<rect x='321' y='834' width='154' height='34' rx='8' fill='#f3f6f9' stroke='#243b53' stroke-width='1.6'/>
<text x='398' y='856' text-anchor='middle'>q16</text>
<path d='M 187 903 H 321' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='211' y='896' >:</text>
<rect x='321' y='886' width='154' height='34' rx='8' fill='#f3f6f9' stroke='#243b53' stroke-width='1.6'/>
<text x='398' y='908' text-anchor='middle'>q17</text>
<path d='M 475 115 C 655 98 655 148 475 131' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='498' y='128' font-size='14'>字母或数字</text>
<path d='M 475 167 C 655 150 655 200 475 183' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='498' y='180' font-size='14'>数字</text>
<path d='M 475 219 C 655 202 655 252 475 235' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='498' y='232' font-size='14'>空白</text>
<rect x='660' y='808' width='156' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='664' y='812' width='148' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='738' y='830' text-anchor='middle'>q15　rop</text>
<path d='M 475 799 H 575 L 650 825 H 660' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<path d='M 475 851 H 575 L 650 825 H 660' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='518' y='791' >=</text>
<text x='518' y='843' >=</text>
<rect x='660' y='886' width='156' height='34' rx='8' fill='#eaf4f1' stroke='#243b53' stroke-width='1.6'/>
<rect x='664' y='890' width='148' height='26' rx='5' fill='none' stroke='#526e76'/>
<text x='738' y='908' text-anchor='middle'>q18　:=</text>
<path d='M 475 903 H 660' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='518' y='895' >=</text>
<rect x='321' y='968' width='154' height='34' rx='8' fill='#f3f6f9' stroke='#243b53' stroke-width='1.6'/>
<text x='398' y='990' text-anchor='middle'>qd</text>
<path d='M 475 977 C 655 960 655 1010 475 993' fill='none' stroke='#243b53' stroke-width='1.5' marker-end='url(#arrow)'/>
<text x='498' y='990' font-size='14'>任意字符</text>
<text x='38' y='1033' >图中的分支线都从 q0 出发。未画出的转移均指向死状态 qd。</text>
<text x='38' y='1060' >字母和数字分别按 ASCII 字母 A–Z、a–z 和十进制数字 0–9 识别。</text>
</g></svg>)DFA"