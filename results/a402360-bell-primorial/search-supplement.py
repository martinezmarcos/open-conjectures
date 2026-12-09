"""Refresh alternate public sources if GitHub's tree API is rate limited."""
from io import BytesIO
import json
import tarfile
from urllib.request import urlopen

for repo in ['google-deepmind/formal-conjectures','VictorLiwentao/fc-palomar-proofs']:
    data = urlopen('https://codeload.github.com/'+repo+'/tar.gz/HEAD').read()
    hits = []
    with tarfile.open(fileobj=BytesIO(data)) as files:
        for f in files:
            if f.isfile() and ('402360' in f.name or b'a402360' in files.extractfile(f).read().lower()):
                hits.append(f.name)
    print(repo, 'path or content matches', hits)
for kind in ['issues','commits']:
    url = 'https://api.github.com/search/'+kind+'?q=A402360'
    d = json.load(urlopen(url))
    print(kind,d['total_count'],[x['html_url'] for x in d['items']])
print('Zenodo',json.load(urlopen('https://zenodo.org/api/records?q=%22A402360%22&size=1'))['hits']['total'])
