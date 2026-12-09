"""Refresh the public-source portion of the novelty check. Output can change."""
import json
import re
from html import unescape
from urllib.request import Request, urlopen


def get(url):
    with urlopen(Request(url, headers={'User-Agent':'A402360-research-check'}), timeout=45) as conn:
        return conn.read().decode()


def plain(html):
    return ' '.join(unescape(re.sub('<[^>]+>', ' ', html)).split())


entry = json.loads(get('https://oeis.org/search?q=id:A402360&fmt=json'))[0]
print('OEIS',entry['comment'])
history = plain(get('https://oeis.org/history?seq=A402360'))
print('Latest public revision',re.search(r'#\d+ by .*?(?= LINKS| STATUS| COMMENTS)',history).group())
draft = plain(get('https://oeis.org/draft/A402360'))
print('Draft reports no pending changes:', 'No pending changes for A402360' in draft)
for url in ('https://openwitness.net/','https://openwitness.net/posts'):
    s = get(url).lower()
    print(url,{term:s.count(term) for term in ('a402360','squarefree factorizations')})
for name in ('lefttosolve2/open-math-agents','google-deepmind/formal-conjectures',
             'VictorLiwentao/fc-palomar-proofs'):
    base = 'https://api.github.com/repos/'+name+'/git/trees/'
    def walk(sha, prefix=''):
        tree = json.loads(get(base+sha+'?recursive=1'))
        if not tree['truncated']:
            return [prefix+x['path'] for x in tree['tree'] if '402360' in x['path']]
        top = json.loads(get(base+tree['sha']))
        assert not top['truncated']
        hits = []
        for x in top['tree']:
            if '402360' in x['path']:
                hits.append(prefix+x['path'])
            if x['type'] == 'tree':
                hits.extend(walk(x['sha'],prefix+x['path']+'/'))
        return hits
    head = json.loads(get(base+'HEAD'))['sha']
    print(name,head,'matching paths',walk(head))
for kind in ('issues','commits'):
    result = json.loads(get('https://api.github.com/search/'+kind+'?q=A402360'))
    print(kind,result['total_count'],[(x.get('title'),x['html_url']) for x in result['items']])
print('Zenodo',json.loads(get('https://zenodo.org/api/records?q=%22A402360%22&size=1'))['hits']['total'])
